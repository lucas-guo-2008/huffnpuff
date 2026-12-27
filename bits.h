#pragma once

#include <stdexcept>
#include <vector>
#include <cstdint>

struct BitWriter {
    std::vector<uint8_t> output;
    uint8_t current_byte = 0b00000000;
    int n = 0;

    void write_bit(int x) {
        current_byte = current_byte | (x << n);
        n++;
        if (n > 7) {
            output.push_back(current_byte);
            current_byte = 0b00000000;
            n = 0;
        }
    }

    void flush() {
        if (n != 0) {
            output.push_back(current_byte);
        }
        n = 0;
        current_byte = 0b00000000;
    }
};

struct BitReader {
    std::vector<uint8_t> bytes;
    int current_byte = 0;
    int n = 0;

    BitReader(std::vector<uint8_t> b) : bytes(b) {}

    uint8_t read_bit() {
        if (current_byte >= static_cast<int>(bytes.size())) {
            throw std::runtime_error("index of current byte being read exceeds input size");
        }
        uint8_t curr = bytes[current_byte];
        uint8_t res = 0b00000001 & (curr >> n);
        n++;
        if (n > 7) {
            current_byte++;
            n = 0;
        }
        return res;
    }
};