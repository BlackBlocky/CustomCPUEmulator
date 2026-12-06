#pragma once

#include <cstdint>
#include <map>

namespace mc {

    const std::map<char, uint8_t> ASCII_MAP = {
        {'\0', 0},
        {' ', 1},
        {'_', 2},

        {'0', 3},
        {'1', 4},
        {'2', 5},
        {'3', 6},
        {'4', 7},
        {'5', 8},
        {'6', 9},
        {'7', 10},
        {'8', 11},
        {'9', 12},

        {'A', 13},
        {'B', 14},
        {'C', 15},
        {'D', 16},
        {'E', 17},
        {'F', 18},
        {'G', 19},
        {'H', 20},
        {'I', 21},
        {'J', 22},
        {'K', 23},
        {'L', 24},
        {'M', 25},
        {'N', 26},
        {'O', 27},
        {'P', 28},
        {'Q', 29},
        {'R', 30},
        {'S', 31},
        {'T', 32},
        {'U', 33},
        {'V', 34},
        {'W', 35},
        {'X', 36},
        {'Y', 37},
        {'Z', 38},

        {'+', 39},
        {'-', 40},
        {'*', 41},
        {'/', 42},
        {'#', 43},
        {'^', 44},

        {'.', 45},
        {',', 46},
        {'-', 47},
        {'\"', 48},
        {'!', 49},
        {'?', 50},

        {'(', 51},
        {')', 52},
    };

    const std::map<uint8_t, char> ASCII_MAP_R = [](){
        std::map<uint8_t, char> result;

        for(std::pair<char, uint8_t> entry : ASCII_MAP) {
            result[entry.second] = entry.first;
        }

        return result;
    }();

}
