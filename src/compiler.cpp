#include "compiler.h"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
#include <ranges>
#include <iostream>

#include "asciiTable.h"
#include "compileMaps.h"



/*
 * Pre-Processor - Split the String into a array of lines and remove comments/empy lines. Remove unneeded Whitespaces and replace all with a ' '.
 *                 The Following line formlat the something like this: "OPCODE arg1,arg2,arg3"
 * Lexer         - Convert Data into a usable alphabet
 * Compiler      - Compile to actual uint16_t words
 */

// General Data


static constexpr char WHITE_SPACES[3] = {' ', '\t', '\r'};
static constexpr char LINE_SEPERATOR = '\n';
static constexpr char COMMENT_SYMBOL = '#';

static constexpr char STRING_SYMBOLS[2] = {'\"', '\''};
static constexpr char STRING_ESCAPE = '\\';

static std::vector<std::string> pre_processor(const std::string& asmCode) {
    std::vector<std::string> result;
    auto lineSplittedCode = std::views::split(asmCode, '\n');

    for (auto part : lineSplittedCode) {
        std::string line(part.begin(), part.end()); // makes a copy

        bool whiteSpaceNeeded = true; // Only after the OPCODE
        bool beforeFirstOpcode = true;

        bool inStringMode = false;
        bool stringIsEscaped = false;
        char stringStartSymbol;

        std::stringstream builder;
        int i = 0;
        while (i < line.length()) {
            // Check if in string
            if ((line[i] == STRING_SYMBOLS[0] || line[i] == STRING_SYMBOLS[1]) && !stringIsEscaped) {
                if (!inStringMode) {
                    inStringMode = true;
                    stringStartSymbol = line[i];
                } else {
                    inStringMode = false;
                    if (stringStartSymbol != line[i]) {
                        // " and ' were mixed up
                        throw std::runtime_error("\" and \' being mixed up somewhere!");
                        exit(1);
                    }
                }
            }
            if (inStringMode) {
                if (line[i] == STRING_ESCAPE && !stringIsEscaped) {
                    stringIsEscaped = true;
                    i++; continue;
                }
                if (stringIsEscaped) stringIsEscaped = false;

                builder << line[i];
                i++; continue;
            }

            // Skip comments
            if (line[i] == '#') {
                break;
            }

            // Whitespaces
            bool charIsWhitespace = (line[i] == WHITE_SPACES[0] || line[i] == WHITE_SPACES[1] || line[i] == WHITE_SPACES[2]);
            if (charIsWhitespace && whiteSpaceNeeded && !beforeFirstOpcode) {
                builder << WHITE_SPACES[0];
                whiteSpaceNeeded = false;
                i++; continue;
            }
            else if ((charIsWhitespace && !whiteSpaceNeeded) || (charIsWhitespace && beforeFirstOpcode)) {
                i++; continue;
            }

            builder << line[i++];
            beforeFirstOpcode = false;
        }

        // Check if String wasnt closed error
        if(inStringMode) {
            throw std::runtime_error("String wasnt closed!");
            exit(1);
        }

        std::string builderResult = builder.str();
        if (!builderResult.empty()) {
            // There might be a space after the first opcode, and nothing just followed. Remove it is still there
            if (builderResult[builderResult.length()-1] == WHITE_SPACES[0] ||
                builderResult[builderResult.length()-1] == WHITE_SPACES[1] ||
                builderResult[builderResult.length()-1] == WHITE_SPACES[2])
                builderResult.pop_back();
            result.push_back(builderResult);
        }
    }

    return result;
}



constexpr static char ARGUMENT_SEPERATOR = ',';

enum class AsmTokenType {
  OPCODE, REGISTER, ADDRESS, IMMEDIATE, NONE
};

const std::unordered_map<AsmTokenType, std::string> ASMTOKENTYPE_TO_STR = {
  {AsmTokenType::OPCODE, "OPCODE"},
  {AsmTokenType::REGISTER, "REGISTER"},
  {AsmTokenType::ADDRESS, "ADDRESS"},
  {AsmTokenType::IMMEDIATE, "IMMEDIATE"},
  {AsmTokenType::NONE, "NONE"}
};

typedef struct {
    AsmTokenType type;
    std::string textData;
    uint8_t data;
} AsmToken;

typedef struct {
    std::vector<AsmToken> tokens;
} AsmTokenLine;

void lower(std::string& s) {
    for (char& x: s) {
        x = std::tolower(x);
    }
}

uint8_t parse_immediate_str(const std::string& s, const size_t maxBits, const std::string& errorContext) {
    // Parse
    int v;
    try {
        v = std::stoi(s, nullptr, 0);
    }  catch(...) {
        throw std::runtime_error("Cant parse immediate \"" + s + "\" at line: " + errorContext);
        exit(1);
    }

    if (v < 0) {
        throw std::runtime_error("Neagtive immediates are not allowed at line: " + errorContext);
        exit(1);
    }

    // Check if v is in allowed range
    if (v != 0 && static_cast<int>(std::log2(v)) >= maxBits) {
        throw std::runtime_error("Immediate is larger than allowed size of " + std::to_string(maxBits) + "bits in line: " + errorContext);
        exit(1);
    }
    return static_cast<uint8_t>(v);
}

void lexer_defaultOpcodeLine(std::vector<AsmTokenLine>& tokenList, const std::string& line) {
    AsmTokenLine asmTokenLine;

    // Get the opcode. The Line should be "OPCODE arg1,arg2,..."
    size_t spaceIndex = line.find(' ');
    if (spaceIndex == std::string::npos) spaceIndex = line.length();
    std::string opcode_str = line.substr(0, spaceIndex); lower(opcode_str);
    asmTokenLine.tokens.push_back((AsmToken){.type=AsmTokenType::OPCODE, .textData=opcode_str});

    // Check if opcode exists
    if (!mc::OPCODESTR_TO_ARGUMENT_TEMPLATE.contains(opcode_str)) {
        throw std::runtime_error("Unkown Opcode: \"" + opcode_str + "\" at line: " + line);
    }

    // Process Arguments
    const std::vector<mc::OPCODE_ARGUMENT> argumentList = mc::OPCODESTR_TO_ARGUMENT_TEMPLATE.at(opcode_str);
    size_t lastArgumentSeperatorIndex = spaceIndex; // Because there is a space before the first arg
    int i = 0;
    for (mc::OPCODE_ARGUMENT arg : argumentList) {
        size_t currentArgumentSeperatorIndex = line.find(',', lastArgumentSeperatorIndex+1);

        // Check for to many arguments
        if (currentArgumentSeperatorIndex != std::string::npos && i == argumentList.size()-1) {
            throw std::runtime_error("To many arguments at line: " + line);
        }

        if (currentArgumentSeperatorIndex == std::string::npos) currentArgumentSeperatorIndex  = line.length();
        if (lastArgumentSeperatorIndex+1 >= currentArgumentSeperatorIndex) {
            throw std::runtime_error("Expected " + mc::OPCODE_ARGUMENT_TOSTRING.at(arg) + " at line: \"" + line + "\"");
            exit(1);
        }

        std::string argument_str = line.substr(lastArgumentSeperatorIndex+1, currentArgumentSeperatorIndex- (lastArgumentSeperatorIndex+1));
        lower(argument_str);
        lastArgumentSeperatorIndex = currentArgumentSeperatorIndex;

        switch(arg) {
            case mc::OPCODE_ARGUMENT::REGISTER:
                asmTokenLine.tokens.push_back((AsmToken){.type=AsmTokenType::REGISTER, .textData=argument_str});
                break;
            case mc::OPCODE_ARGUMENT::ADDRESS:
                asmTokenLine.tokens.push_back((AsmToken){.type=AsmTokenType::ADDRESS, .textData=argument_str});
                break;
            case mc::OPCODE_ARGUMENT::IMMEDIATE2BIT:
                asmTokenLine.tokens.push_back((AsmToken{.type=AsmTokenType::IMMEDIATE, .data=parse_immediate_str(argument_str, 2, line)}));
                break;
            case mc::OPCODE_ARGUMENT::IMMEDIATE4BIT:
                asmTokenLine.tokens.push_back((AsmToken{.type=AsmTokenType::IMMEDIATE, .data=parse_immediate_str(argument_str, 4, line)}));
                break;
            case mc::OPCODE_ARGUMENT::IMMEDIATE8BIT:
                asmTokenLine.tokens.push_back((AsmToken{.type=AsmTokenType::IMMEDIATE, .data=parse_immediate_str(argument_str, 8, line)}));
                break;
        }

        i++;
    }

    tokenList.push_back(asmTokenLine);
}

std::vector<AsmTokenLine> lexer(const std::vector<std::string>& codeLines) {
    std::vector<AsmTokenLine> result;

    for (std::string line : codeLines) {
        lexer_defaultOpcodeLine(result, line);
    }

    return result;
}


std::vector<uint16_t> token_to_words(std::vector<AsmTokenLine>& token_lines) {
    std::vector<uint16_t> result;

    for (AsmTokenLine tokenLine : token_lines) {
        uint16_t word = 0;
        size_t bitInsertPos = 0;
        for (AsmToken token : tokenLine.tokens) {
            switch (token.type) {
                case AsmTokenType::OPCODE:
                    if (!mc::OPCODESTR_TO_BYTE.contains(token.textData)) {
                        throw std::runtime_error("Unkown Opcode: " + token.textData);
                        exit(1);
                    }

                    word = word | (mc::OPCODESTR_TO_BYTE.at(token.textData) << bitInsertPos);
                    bitInsertPos += 4;
                    break;
                case AsmTokenType::REGISTER:
                    if (!mc::REGSTR_TO_BYTE.contains(token.textData)) {
                        throw std::runtime_error("Unkown Register: " + token.textData);
                        exit(1);
                    }

                    word = word | (mc::REGSTR_TO_BYTE.at(token.textData) << bitInsertPos);
                    bitInsertPos += 4;
                    break;
                case AsmTokenType::ADDRESS:
                    // TODO: Make this actually intelligent and my use labels. currently a 100% trust thingy that its a number
                    word = word | (parse_immediate_str(token.textData, 8, "Invalid Adress: " + token.textData) << bitInsertPos);
                    bitInsertPos += 8;
                    break;
                case AsmTokenType::IMMEDIATE:
                    // It doesnt matter how long the immediate is, because it is always at the end
                    word = word | (token.data << bitInsertPos);
                    break;
                case AsmTokenType::NONE:
                    throw std::runtime_error("Invalid Token NONE. (This shouldnt happen, compiler bug...)");
                    exit(1);
                    break;
            }
        }

        result.push_back(word);
    }

    return result;
}


std::vector<uint16_t> Compiler::compile(const std::string& asmCode) {
    std::vector<std::string> codeLines = pre_processor(asmCode);

    {
        int i = 0;
        for (std::string s : codeLines) {
            std::cout << std::setw(4) << std::setfill('0') << i++ << " : \"" << s << "\"\n";
        }
    }

    std::vector<AsmTokenLine> tokens = lexer(codeLines);

    std::cout << "\n";

    {
        int i = 0;
        for (AsmTokenLine l : tokens) {
            std::cout << "AsmTokenLine: " << i << "\n";
            for (AsmToken t : l.tokens) {
                std::cout << "{" << std::setfill(' ') << std::setw(9) << ASMTOKENTYPE_TO_STR.at(t.type) << ", textData=\"" << std::setw(8) << t.textData << "\", data=" << std::setw(8) << (int)t.data << "}\n";
            }
            std::cout << "\n";
            i++;
        }

    }

    std::vector<uint16_t> compiled = token_to_words(tokens);

    return compiled;
}

std::vector<uint16_t> Compiler::compile_file(const std::filesystem::path filepath) {
    // Load the file into the string and then just to the default compile
    std::ifstream file(filepath, std::ios::in | std::ios::binary);

    if (!file) {
        throw std::runtime_error("Cannot open file: " + filepath.string());
        exit(1);
    }

    std::ostringstream ss;
    ss << file.rdbuf();

    file.close();

    std::string file_content = ss.str();
    return Compiler::compile(file_content);
}
