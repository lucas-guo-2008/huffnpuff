#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <array>
#include <cmath>

std::vector<uint8_t> readBinaryFile(const std::string& filename) {
    // reads file in binary and places read position at end
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Failed to open file: " + filename);
    }
    // since read position is at end, tellg() returns size of file in bytes, then go to beginning
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    // load whole into buffer
    std::vector<uint8_t> buffer(size);
    file.read(reinterpret_cast<char*>(buffer.data()), size);
    return buffer;
}

int main(int argc, char* argv[]) {
    // check command
    if (argc != 2) {
        std::cerr << "usage: huff <file>";
        return 1;
    }

    // read file
    std::string in = argv[1];
    auto bytes = readBinaryFile(in);
    const std::size_t filesize = bytes.size();
    std::cout << "Read " << filesize << " bytes\n";

    // count different bytes
    std::array<uint64_t, 256> counts = {};
    for (const uint8_t& byte : bytes) {
        counts[byte]++;
    }

    // entropy time!
    double entropy = 0.0;
    for (const auto& count : counts) {
        if (count != 0) {
            entropy -= static_cast<double>(count) / filesize * std::log2(static_cast<double>(count) / filesize);
        }
    }
    std::cout << "Entropy: " << entropy << "\n";
}