/*
 * ASM Overview:
 * Instrukiotn 16 bit (MSB is left)
 * - reg4bit : reg4bit : reg4bit : opcode4bit
 * - addr8bit/immediate(n)bit : reg4bit : opcode4bit
 * The Style is following:
 * - b : a : output : opcode
 * - addr/immediate : input/output : opcode
 *
 * About adressess:
 * An actuial adress is 10bit, but only 8bit are used in LOAD, STORE
 * The other MSB, MSB-1 are switched RMODE, to switch between RAM, ROM and VRAM
 * So basiclly a adresses splitts into 2 parts: mode(2bit) : adr(8bit)
 *
 * (Addresses and can also be adressed via immediates)
 *
 * Opwcodes:
 * - Alu
 * 0x0 - ADD      [Add]                                 reg0 reg1 reg2            : reg0 = reg1 + reg2
 * 0x1 - ADDI     [Add Immediate]                       reg0 reg1 immediate(4bit) : reg0 = reg1 + immediate
 * 0x2 - SUB      [Sub]                                 reg0 reg1 reg2            : reg0 = reg1 - reg2
 * 0x3 - OR       [Bitwise or]                          reg0 reg1 reg2            : reg0 = reg1 | reg2
 * 0x4 - AND      [Bitwise and]                         reg0 reg1 reg2            : reg0 = reg1 & reg2
 * 0x5 - NOT      [Bitwise not]                         reg0 reg1                 : reg0 = ~reg1
 * 0x6 - SL       [Shift Left]                          reg0 reg1 immediate(4bit) : reg0 = reg1 << immediate (logical), fills with 0
 * 0x7 - SR       [Shift Right]                         reg0 reg1 immediate(4bit) : reg0 = reg1 >> immediate (logical), fills with 0
 * - Memory
 * 0x8 - LB       [Load Byte]                           reg0 adr                  : Loads byte at adr into the first 8bits of reg0. Upper bits are replaced with 0
 * 0x9 - LW       [Load Word(2Byte)]                    reg0 adr                  : Loads byte at adr+0 to reg0 bits 7-0 and adr+1 to reg0 bits 15-8
 * 0xA - SB       [Write Byte]                          reg0 adr                  : Stores first 8bits of reg0 into adr. Upper bits are replaced with 0
 * 0xB - SW       [Write Word(2Byte)]                   reg0 adr                  : Stores reg0 7-0 to adr+0 and reg0 15-8 to adr+1
 * 0xC - RMODE    [Memory Mode]                         immediate(2bit)           : Switches memory modes. 00,01 = ROM, 10 = RAM, VRAM = 11
 * - Logic
 * 0xD - JALR     [Jump and Link Regsiter]              reg0 reg1                 : Jumps to reg0 as addr, and sets reg1 to pc+4 (Dont forget about Memory Mode)
 * 0xE - JALRZ    [JALR if zero]                        reg0 reg1 reg2            : if (reg2 == 0) PC = reg0, and reg1=pc+4 (Dont forget about Memory Mode)
 * - MISC
 * 0xF - SLOWI    [Set Lower Immediate]                 reg0 immediate(8bit)      : Sets bits 7-0 from reg0 to immediate. 15-8 will be set to 0.
 *
 * Special Words:
 * 0x0000 - HALT [Stop CPU]     : Stops the CPU.
 *
 * Other immediates values:
 * The 4bit opcode doesnt have space for a lot of immediate values
 * So the best option is to just store them in the ROM and load them, or just use globals.
 * Note that that you should put the values AFTER the last instruction. Otherwise UB
 *
 * Registers:
 * - Common
 * 0x0 - ZERO : Always 0
 * 0x1 - PC   : Programm Counter
 * 0x2 - SP   : Starts ats at RAM - 10 00000000
 * 0x3 - ra   : Return Address
 * - Flags (Set by ALU depending on the result) (0=False, 1=True)
 * 0x4 - fr   : Flag Register. bit0= Zero, bit1= Carry, bit2= Negative, bit3= Overflow
 * - Sepcial Registers
 * 0x5 - rr   : Random Register. Will always contain a random value on read. Writing to it wont effect it.
 * 0x6 - ao   : Address Offset. Will ALWAYS manipulate to all Memory opcodes to any given addr with addr = addr+ao. Jumps are NOT AFFECTED. Starts at 0
 * - General Purpose
 * 0x7 - s0
 * 0x8 - s1
 * 0x9 - s2
 * 0xA - s3
 * 0xB - s4
 * 0xC - s5
 * 0xD - t0
 * 0xE - t1
 * 0xF - t2
 *
 * Important Info:
 * - CPU always starts reading at 0x000
 * - Entire Memory Range is 0x000 - 0x3FF
 * - Registers are 16bit. So 0x0000 - 0xFFFF
 * - Not the entire Memory actually exists, following actually exists
 *   - 00 0x00 - 0xFF(255)
 *   - 01 doesnt exists yet
 *   - 10 0x00 - 0x0F(15)
 *   - 11 0x00 - 0x3F(63)
 * - Reading/Writing from non existiting memory will cause UB!
 * - Every number will the viewed as UNSINGED. No exception!
 */

/*
 * Compiler will compile every line unitl it reaches a \n or #
 * Whitespaces are ' ' '\t'
 * The Compiler will just compile the Symbols into int16_t values
 */

#pragma once

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace Compiler {
    std::vector<uint16_t> compile(const std::string& asmCode);
    std::vector<uint16_t> compile_file(const std::filesystem::path filepath);
}
