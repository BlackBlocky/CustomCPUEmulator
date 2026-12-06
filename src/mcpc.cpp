#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <format>

#include "vm.h"
#include "compiler.h"

std::string convertNum(uint16_t num, int mode) {
    std::stringstream ss;
    if (mode == 0) {
        ss << "0x" << std::right << std::setfill('0') << std::setw(3) << std::hex << num;
    }
    else if (mode == 1) {
        ss << "0x" << std::right << std::setfill('0') << std::setw(4) << std::hex << num;
    }

    else if (mode == 2) {
        std::string binaryNumber = std::format("{:010b}", num);
        ss << "0b" << binaryNumber;
    }
    else if (mode == 3) {
        std::string binaryNumber = std::format("{:016b}", num);
        ss << "0b" << binaryNumber;
    }

    return ss.str();
}

void printInt16Hex(std::vector<uint16_t>& vec, int mode) {
    std::stringstream ss;
    size_t counter = 0;
    size_t lineNr = 0;
    for (uint16_t i : vec) {
        if(counter >= 10) {
            ss << "\n";
            counter = 0;
        }
        if(lineNr % 10 == 0) {
            ss << "Addr: " << convertNum(lineNr, mode)  << " // ";
        }
        ss << convertNum(i, mode+1) << ", ";
        counter++;
        lineNr++;
    }

    std::string res = ss.str();
    res = res.substr(0, res.length() - 2);
    std::cout << res << "\n";
}

int main() {

    std::cout << "Starting McPcV1 - Emulator...\n";

    std::string otherASM =
    "# Doing some stuff here\n"
    "Add s0, t1, t2\n"
    "Addi t0, t0, 1\n"
    "SUB s0, s0, t1\n"
    "#Another comment!!\n"
    "   or s2, t0, t2\n"
    "   and s2, t0, t1\n"
    "   not s2, t0#hello there\n"
    "sl s2, t0, 15\n"
    "sr s2, t0, 15\n"

    "  lw  s0,   255\n"
    "sw s0, 150 # Another comment ig\n";



    std::vector<uint16_t> result = Compiler::compile_file("test.s");
    printInt16Hex(result, 0);

    std::cout << "\n";

    std::vector<uint8_t> mem = Vm::memoryFromWords(result);
    std::cout << Vm::scanMemory(mem);

    std::cout << "\n";
    Vm::rumVM(mem, 50);

    return 0;
}
