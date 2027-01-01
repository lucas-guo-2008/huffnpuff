#pragma once

#include <vector>

#include "bits.h"
#include "tree.h"
#include "codes.h"

std::vector<uint8_t> compress(const std::vector<uint8_t>& bytes) {
    // count bytes, build tree, get lengths and codes
    std::vector<uint8_t> compressed = {};
    std::array<uint64_t, 256> counts = {};
    for (const uint8_t& byte : bytes) {
        counts[byte]++;
    }
    Tree tree(counts);
    std::array<uint8_t, 256> lengths = get_lengths(tree);
    std::array<uint64_t, 256> codes = make_codes(lengths);

    // add 8 size bytes
    uint64_t size = static_cast<uint64_t>(bytes.size());
    for (int i = 0; i < 8; i++) {
        compressed.push_back(size >> (8*i) & 0b11111111);
    }

    // add 256 lengths
    compressed.insert(compressed.end(), lengths.begin(), lengths.end());

    // write the bits
    BitWriter w;
    uint8_t length;
    uint64_t code;
    for (const uint8_t& byte : bytes) {
        length = lengths[byte];
        code = codes[byte];
        while (length > 0) {
            w.write_bit((code >> (length - 1)) & 1);
            length--;
        }
    }
    w.flush();
    compressed.insert(compressed.end(), w.output.begin(), w.output.end());

    return compressed;
}