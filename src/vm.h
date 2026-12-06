#pragma once

#include <string>
#include <cstdint>
#include <vector>

namespace Vm {
    int rumVM(std::vector<uint8_t>& memory, long tick_delay_ms);

    std::vector<uint8_t> memoryFromWords(std::vector<uint16_t>& words);
    std::string scanMemory(std::vector<uint8_t>& mem);
    std::string renderDisplay(std::vector<uint8_t>& mem);
}
