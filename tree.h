#pragma once

#include <vector>
#include <array>
#include <cstdint>
#include "heap.h"

struct Node {
    // leaves have no children, use -1 for left, right indices
    uint64_t count;
    uint8_t byte;
    int left_ind = -1, right_ind = -1;

    Node(uint64_t c, uint8_t b) : count(c), byte(b) {}
};

struct Tree {
    std::array<uint64_t, 256> counts{};
    std::vector<Node> nodes;
    int root = -1;

    Tree(std::array<uint64_t, 256> c) : counts(c) {
        Heap heap;
        // initialize full heap with counts of bytes
        for (int i = 0; i < 256; i++) {
            if (counts[i] > 0) {
                Node leaf(counts[i], i);
                nodes.push_back(leaf);
                Item item;
                item.count = counts[i];
                item.index = static_cast<int>(nodes.size()) - 1;
                heap.push(item);
            }
        }
        // merging to make the huffman tree
        while (heap.size() > 1) {
            Item first = heap.pop();
            Item second = heap.pop();
            Node new_node(first.count + second.count, 1);
            new_node.left_ind = first.index;
            new_node.right_ind = second.index;
            nodes.push_back(new_node);
            Item new_item;
            new_item.count = first.count + second.count;
            new_item.index = static_cast<int>(nodes.size()-1);
            heap.push(new_item);
        }

        // what's left in the heap is the root
        if (heap.size() > 0) {
            root = heap.pop().index;
        }
    }
};