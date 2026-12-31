#include <iostream>
#include <array>
#include <cassert>

#include "codes.h"

Tree mktree(std::vector<uint8_t> bytes) {
    std::array<uint64_t, 256> counts = {}; 
    for (const uint8_t& byte : bytes) {
        counts[byte]++;
    }
    Tree tree(counts);
    return tree;
}

int main() {
    // just testing
    std::vector<uint8_t> test1 = {'a','a','a','a','b','b','c','d'};
    Tree tree1 = mktree(test1);
    std::array<uint8_t, 256> lengths1 = get_lengths(tree1);
    assert(lengths1['a'] == 1);
    assert(lengths1['b'] == 2);
    assert(lengths1['c'] == 3);
    assert(lengths1['d'] == 3);
    for (int i = 0; i < 97; i++) {
        assert(lengths1[i] == 0);
    }
    for (int j = 101; j < 256; j++) {
        assert(lengths1[j] == 0);
    }

    // aaa gives 1
    std::vector<uint8_t> test2 = {'a', 'a', 'a'};
    Tree tree2 = mktree(test2);
    std::array<uint8_t, 256> lengths2 = get_lengths(tree2);
    assert(lengths2['a'] == 1);

    // empty gives all zeros
    std::vector<uint8_t> test3 = {};
    Tree tree3 = mktree(test3);
    std::array<uint8_t, 256> lengths3 = get_lengths(tree3);
    for (int i = 0; i < 256; i++) {
        assert(lengths3[i] == 0);
    }

    // abracadabra count x length adds up to 23
    std::vector<uint8_t> test4 = {'a', 'b', 'r', 'a', 'c', 'a', 'd', 'a', 'b', 'r', 'a'};
    Tree tree4 = mktree(test4);
    std::array<uint8_t, 256> lengths4 = get_lengths(tree4);
    int val = 0;
    for (int i = 0; i < 256; i++) {
        val += lengths4[i] * tree4.counts[i];
    }
    assert(val == 23);

    // ok now for actual code generation
    std::vector<uint8_t> test5 = {'a','a','a','a','b','b','c','d'};
    Tree tree5 = mktree(test5);
    std::array<uint8_t, 256> lengths5 = get_lengths(tree5);
    std::array<uint64_t, 256> codes5 = make_codes(lengths5);
    assert(codes5['a'] == 0b0);
    assert(codes5['b'] == 0b10);
    assert(codes5['c'] == 0b110);
    assert(codes5['d'] == 0b111);

    // a2 b2 c2 d3 e3 (nothing has length 1)
    std::array<uint8_t, 256> lengths6 = {};
    lengths6['a'] = 2;
    lengths6['b'] = 2;
    lengths6['c'] = 2;
    lengths6['d'] = 3;
    lengths6['e'] = 3;
    std::array<uint64_t, 256> codes6 = make_codes(lengths6);
    assert(codes6['a'] == 0b00);
    assert(codes6['b'] == 0b01);
    assert(codes6['c'] == 0b10);
    assert(codes6['d'] == 0b110);
    assert(codes6['e'] == 0b111);

    std::cout << "all passed!" << "\n";
}