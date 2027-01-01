#include <iostream>
#include <cassert>

#include "compress.h"

int main() {
    std::vector<uint8_t> bytes1 = {'a', 'a', 'a', 'a', 'b', 'b', 'c', 'd'};
    std::vector<uint8_t> res1 = compress(bytes1);
    for (const uint8_t& t : res1) {
        std::cout << static_cast<int>(t) << " ";
    }
    assert(res1[0] == 8); // original size is 8 bytes
    assert(res1.size() == 266); // 266 total bytes: 8 size, 256 lengths, 2 bytes of compressed
    assert(res1[static_cast<int>(res1.size()) - 2] == 0x50);
    assert(res1[static_cast<int>(res1.size()) - 1] == 0x3B);

    std::vector<uint8_t> bytes2;
    for (int i = 0; i < 1000; i++) {
        bytes2.push_back('a');
    }
    std::vector<uint8_t> res2 = compress(bytes2);
    assert(res2[0] == 232);
    assert(res2[1] == 3);
    assert(res2[2] == 0);

    std::cout << "\n" << "all passed!" << "\n";
}