#include "vm.h"
#include <array>
#include <corecrt.h>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <ios>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <iostream>


#include "asciiTable.h"
#include "compileMaps.h"


std::vector<uint8_t> Vm::memoryFromWords(std::vector<uint16_t>& words) {
    std::vector<uint8_t> result(1 << 10); // 1024byte / 2^10

    // Check if to much words
    if (words.size() > (1 << 9) / 2) {
        throw std::runtime_error(
            "VM: To many words! Max capacity is 256, but here are " + std::to_string(words.size()) + " words!");
        exit(1);
    }

    // Insert the words
    for (int i = 0; i < words.size(); i++) {
        int write_adr = i * 2;
        result[write_adr+0] = words[i] & 0x00FF;
        result[write_adr+1] = (words[i] & 0xFF00) >> 8;
    }

    return result;
}

std::string Vm::scanMemory(std::vector<uint8_t>& mem) {
    std::stringstream ss;

    for (size_t mode = 0x000; mode < 0x400; mode += 0x100) {
        ss << "------------------------------------ Mode " << std::hex << mode / 0x100 << "------------------------------------ \n";
        for (size_t offset = 0; offset <= 0xFF; offset++) {
            size_t curAdr = mode + offset;
            ss << "x" << std::hex << std::setfill('0') << std::setw(2) << (int)mem[curAdr] << ", ";
            if ((offset+1) % 16 == 0) ss << "\n";
        }
    }

    return ss.str();
}

std::string Vm::renderDisplay(std::vector<uint8_t>& mem) {
    std::stringstream ss;

    ss << '+' << std::string(33, '-') << "+";
    size_t memMode = 0x300;
    for (size_t offset = 0; offset <= 0xFF; offset ++) {
        size_t curAdr = memMode + offset;

        // Detect if new line
        if (offset % 16 == 0) {
            ss << ((offset != 0) ? " |" : "") << "\n|";
        }

        if (mem[curAdr] != 0) {
            ss << std::setw(2) << mc::ASCII_MAP_R.at(mem[curAdr]);
        } else {
            ss << std::setw(2) << ' ';
        }
    }
    ss << " |\n";
    ss << '+' << std::string(33, '-') << "+";

    return ss.str();
}

std::string renderRegisters(std::array<uint16_t, 16>& regs) {
    std::stringstream ss;

    ss << "+" << std::string(73, '-') << "+";
    for (size_t i = 0; i < regs.size(); i++) {
        // Detect if new line
        if (i % 4 == 0) {
            ss << ((i != 0) ? "|" : "") << "\n| ";
        }

        ss << mc::BYTE_TO_REGSTR.at(i) << "=" <<
            std::hex << "x" << std::setfill('`') << std::setw(5) << regs[i] << "/" <<
            std::dec << "d" << std::setfill('`') << std::setw(5) << regs[i]
            << "  ";
    }
    ss << "|\n";
    ss << "+" << std::string(73, '-') << "+";

    return ss.str();
}

void handleOpcode(std::vector<uint8_t>& mem, std::array<uint16_t, 16>& regs,
                    uint16_t& rmode, uint16_t& ao,
                    uint8_t opcode, uint16_t instr) {
    // define possible acceses here, for reducing redundency
    uint8_t reg0 = (instr & 0x00F0) >> 4;
    uint8_t reg1 = (instr & 0x0F00) >> 8;
    uint8_t reg2 = (instr & 0xF000) >> 12;

    uint8_t imm4 = (instr & 0xF000) >> 12;
    uint8_t imm2 = (instr & 0x0030) >> 4;
    uint8_t imm8 = (instr & 0xFF00) >> 8;

    uint8_t adr = (instr & 0xFF00) >> 8;

    // handle
    switch (opcode) {
        case 0x0: // Add
            regs[reg0] = regs[reg1] + regs[reg2];
            break;
        case 0x1: // Addi
            regs[reg0] = regs[reg1] + imm4;
            break;
        case 0x2: // Sub
            regs[reg0] = regs[reg1] - regs[reg2];
            break;
        case 0x3: // Or
            regs[reg0] = regs[reg1] | regs[reg2];
            break;
        case 0x4: // And
            regs[reg0] = regs[reg1] & regs[reg2];
            break;
        case 0x5: // Not
            regs[reg0] = ~regs[reg1];
            break;
        case 0x6: // Sl
            regs[reg0] = regs[reg1] << imm4;
            break;
        case 0x7: // Sr
            regs[reg0] = regs[reg1] >> imm4;
            break;
        case 0x8: // Lb
            regs[reg0] = mem[(rmode << 8) + ao + adr];
            break;
        case 0x9: // Lw
            regs[reg0] = (mem[(rmode << 8) + ao + adr]) | (mem[(rmode << 8) + ao + adr + 1] << 8);
            break;
        case 0xA: // Sb
            mem[(rmode << 8) + ao + adr] = regs[reg0] & 0x00FF;
            break;
        case 0xB: // Sw
            mem[(rmode << 8) + ao + adr] = regs[reg0] & 0x00FF;
            mem[(rmode << 8) + ao + adr+1] = (regs[reg0] & 0xFF00) >> 8;
            break;
        case 0xC: // RMode
            rmode = imm2;
            break;
        case 0xD: // JALR
            break;
        case 0xE: // JALRZ
            break;
        case 0xF: // SLOWI
            regs[reg0] = imm8;
            break;
    }
}

int Vm::rumVM(std::vector<uint8_t>& mem, long tick_delay_ms) {
    // init registers
    std::array<uint16_t, 16> regs;

    regs[(size_t)mc::REGSTR_TO_BYTE.at("zero")] = 0;
    uint16_t& pc = regs[(size_t)mc::REGSTR_TO_BYTE.at("pc")];
    uint16_t& sp = regs[(size_t)mc::REGSTR_TO_BYTE.at("sp")];
    uint16_t& ao = regs[(size_t)mc::REGSTR_TO_BYTE.at("ao")];
    pc = 0;
    sp = 0x200;
    ao = 0;

    uint16_t rmode = 0;

    // Starting loop. Run until pc > 0x1FF or currend instruction is 0xFFFF
    for (
        uint16_t instr = mem[pc] | (mem[pc+1] << 8);
        pc < (0x1FF - 1) && instr != 0xFFFF;
        pc += 2, instr = mem[pc] | (mem[pc+1] << 8)
    ) {
        uint8_t opcode = instr & 0x000F;
        handleOpcode(mem, regs, rmode, ao, opcode, instr);
        regs[0] = 0; // Make sure zero regsiter stays zero
    }

    std::cout << renderRegisters(regs) << "\n" << renderDisplay(mem) << "\n";
    std::cout << "Virtual Programm ended.\n";

    return 0;
}
