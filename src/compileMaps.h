#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace mc {

    enum class OPCODE_ARGUMENT {
      REGISTER, IMMEDIATE4BIT, IMMEDIATE2BIT, IMMEDIATE8BIT, ADDRESS
    };

    const std::map<OPCODE_ARGUMENT, std::string> OPCODE_ARGUMENT_TOSTRING = {
        {OPCODE_ARGUMENT::REGISTER, "register"},
        {OPCODE_ARGUMENT::IMMEDIATE4BIT, "immediate(4bit)"},
        {OPCODE_ARGUMENT::IMMEDIATE2BIT, "immediate(2bit)"},
        {OPCODE_ARGUMENT::IMMEDIATE8BIT, "immediate(8bit)"},
        {OPCODE_ARGUMENT::ADDRESS, "address"}
    };

    const std::unordered_map<std::string, std::vector<OPCODE_ARGUMENT>> OPCODESTR_TO_ARGUMENT_TEMPLATE = {
        {"add",   {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER}},
        {"addi",  {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::IMMEDIATE4BIT}},
        {"sub",   {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER}},
        {"or",    {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER}},
        {"and",   {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER}},
        {"not",   {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER}},
        {"sl",    {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::IMMEDIATE4BIT}},
        {"sr",    {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::IMMEDIATE4BIT}},

        {"lb",    {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::ADDRESS}},
        {"lw",    {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::ADDRESS}},
        {"sb",    {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::ADDRESS}},
        {"sw",    {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::ADDRESS}},
        {"rmode", {OPCODE_ARGUMENT::IMMEDIATE2BIT}},

        {"jalr",     {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER}},
        {"jalrz",    {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::REGISTER}},

        {"slowi",   {OPCODE_ARGUMENT::REGISTER, OPCODE_ARGUMENT::IMMEDIATE8BIT}}
    };

    const std::unordered_map<std::string, uint8_t> OPCODESTR_TO_BYTE = {
        {"add",   0x0},
        {"addi",  0x1},
        {"sub",   0x2},
        {"or",    0x3},
        {"and",   0x4},
        {"not",   0x5},
        {"sl",    0x6},
        {"sr",    0x7},

        {"lb",    0x8},
        {"lw",    0x9},
        {"sb",    0xA},
        {"sw",    0xB},
        {"rmode", 0xC},

        {"jalr",  0xD},
        {"jalrz", 0xE},

        {"slowi", 0xF}
    };

    const std::unordered_map<std::string, uint16_t> UPCODE_SPECIAL_TO_16bit = {
        {"halt", 0x0000},
    };

    const std::unordered_map<std::string, uint8_t> REGSTR_TO_BYTE = {
        {"zero", 0x0},
        {"pc",   0x1},
        {"sp",   0x2},
        {"ra",   0x3},

        {"fr",   0x4},

        {"rr",   0x5},
        {"ao",   0x6},

        {"s0",   0x7},
        {"s1",   0x8},
        {"s2",   0x9},
        {"s3",   0xA},
        {"s4",   0xB},
        {"s5",   0xC},
        {"t0",   0xD},
        {"t1",   0xE},
        {"t2",   0xF}
    };

    const std::unordered_map<uint8_t, std::string> BYTE_TO_REGSTR = {
        {0x0, "00"},
        {0x1, "pc"},
        {0x2, "sp"},
        {0x3, "ra"},

        {0x4, "fr"},

        {0x5, "rr"},
        {0x6, "ao"},

        {0x7, "s0"},
        {0x8, "s1"},
        {0x9, "s2"},
        {0xA, "s3"},
        {0xB, "s4"},
        {0xC, "s5"},
        {0xD, "t0"},
        {0xE, "t1"},
        {0xF, "t2"}
    };

}
