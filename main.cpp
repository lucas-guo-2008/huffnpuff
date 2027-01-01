#include <iostream>
#include <fstream>
#include <vector>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <array>
#include <cmath>

#include "compress.h"

std::vector<uint8_t> readBinaryFile(const std::string& filename) {
    // reads file in binary and places read position at end
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::runtime_error("Failed to open file: " + filename);
    }
    // since read position is at end, tellg() returns size of file in bytes, then go to beginning
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    // load whole file into buffer
    std::vector<uint8_t> buffer(size);
    file.read(reinterpret_cast<char*>(buffer.data()), size);
    return buffer;
}

void writeBinaryFile(const std::string& filename, std::vector<uint8_t> compressed) {
    // writes file in binary
    std::ofstream file (filename, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Failed to make/open file: " + filename);
    }
    file.write(reinterpret_cast<char*>(compressed.data()), compressed.size());
    file.close();
}

double get_entropy(const std::vector<uint8_t>& bytes, std::size_t filesize) {
    // entropy time!
    std::array<uint64_t, 256> counts = {};
    for (const uint8_t& byte : bytes) {
        counts[byte]++;
    }
    double entropy = 0.0;
    for (const uint64_t& count : counts) {
        if (count != 0) {
            entropy -= static_cast<double>(count) / filesize * std::log2(static_cast<double>(count) / filesize);
        }
    }
    return entropy;
}

int main(int argc, char* argv[]) {
    // check argc; usage huff <mode> <input file> <output file>
    if (argc != 4) {
        std::cerr << "usage: huff <mode> <input file> <output file>" << "\n";
        return 1;
    }

    // compression or decompression
    std::string mode = argv[1];
    std::string in = argv[2];
    std::string out = argv[3];
    if (mode != "c") {
        std::cerr << "only compression is available currently, <mode> = c" << "\n";
        return 1;
    }

    std::vector<uint8_t> bytes;
    try {
        // read file
        bytes = readBinaryFile(in);
        const std::size_t filesize = bytes.size();
        if (filesize == 0) {
            std::cout << "Nothing to compress, given empty file" << "\n";
            return 0;
        }
        std::cout << "Read " << filesize << " bytes\n";

        // compress and write
        std::vector<uint8_t> compressed = compress(bytes);
        writeBinaryFile(out, compressed);

        // calculate entropy and compare to actual compression
        double entropy = get_entropy(bytes, filesize);
        std::cout << "Entropy: \t\t" << entropy << " bits/byte\n";
        std::cout << "Compression result:\t" << (8.0 * compressed.size() / filesize) << " bits/byte\n";
    }
    catch (std::exception& e) {
        std::cerr << e.what() << "\n";
        return 1;
    }
}