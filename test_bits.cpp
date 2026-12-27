#include <iostream>
#include <vector>
#include <cassert>
#include <cstdint>
#include <random>
#include "bits.h"

std::vector<uint8_t> run_write_tests(std::vector<uint8_t> in) {
    BitWriter test;
    for (const auto& bit : in) {
        test.write_bit(bit);
    }
    test.flush();
    return test.output;
}

std::vector<uint8_t> run_read_tests(std::vector<uint8_t> bytes, std::size_t amt) {
    BitReader test{bytes};
    std::vector<uint8_t> read;
    for (std::size_t i = 0; i < amt; i++) {
        read.push_back(test.read_bit());
    }
    return read;
}

int main() {
    // manual tests
    std::vector<std::vector<uint8_t>> cases = {
        {0,0,0,0,1,0,1,0,1,1,0,1,1,1},
        {},
        {1},
        {1,1,1,1,1,1,1,1},
        {1,1,1,1,1,1,1,1,1},
    };
    std::vector<std::vector<uint8_t>> answers = {
        {0x50, 0x3B},
        {},
        {0x01},
        {0xFF},
        {0xFF, 0x01},
    };
    assert(answers.size() == cases.size());
    for (std::size_t i = 0; i < cases.size(); i++) {
        assert(answers[i] == run_write_tests(cases[i]));
        assert(run_read_tests(answers[i], cases[i].size()) == cases[i]);
    }

    // testing random round trip: 
    // generate list of 0s/1s of random length, write it, and read back, check it matches original
    // repeat 1000 times
    std::mt19937 gen(0);
    std::uniform_int_distribution<std::size_t> length_dist(0,1000);
    std::bernoulli_distribution bit_dist(0.5);
    std::size_t len;
    for (int i = 0; i < 1000; i++) {
        // generate stuff
        len = length_dist(gen);
        std::vector<uint8_t> out(len);

        for (std::size_t j = 0; j < len; j++) {
            out[j] = static_cast<uint8_t>(bit_dist(gen));
        }

        assert(out == run_read_tests(run_write_tests(out), len));
    }

    std::cout << "all passed!" << "\n";
}
