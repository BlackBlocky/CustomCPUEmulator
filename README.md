# Custom CPU Emulator (McPc)

A small experimental virtual computer written in C++23 in mid-2026. Inspired by RISC-V and a university computer architecture course, this project explores the design of a custom instruction set, assembler and CPU emulator. The original idea was to eventually build a computer in Minecraft.

## Features

- Custom 16-bit instruction format with 4-bit opcodes
- Assembler that translates custom assembly syntax into binary instructions
- 16 registers with 16-bit values
- 1 KiB of addressable memory, divided into program storage, RAM and VRAM
- Arithmetic, bitwise operations and byte/word memory access
- Memory-mapped 16 × 16 character display rendered in the terminal
- Register and memory dumps for debugging

## Example

The included `test.s` program performs arithmetic and writes `HEY!` and `HOW!` to video memory.

The project uses CMake and C++23. The executable (`McPc`) loads `test.s` from its working directory.

## Project status

This is a completed learning experiment rather than a fully implemented CPU architecture. Jump instructions remain unimplemented, and the original Minecraft computer was not built.

---
*This README was written by ChatGPT (OpenAI), based on the project source code and portfolio description.*
