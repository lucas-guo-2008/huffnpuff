#pragma once

#include <array>
#include "tree.h"

void walk_lengths(const Tree& tree, int ind, int depth, std::array<uint8_t, 256>& lengths) {
    Node start = tree.nodes[ind];
    if (start.left_ind == -1 && start.right_ind == -1) {
        lengths[start.byte] = depth; 
    }
    else {
        walk_lengths(tree, start.left_ind, depth+1, lengths);
        walk_lengths(tree, start.right_ind, depth + 1, lengths);
    }
}

std::array<uint8_t, 256> get_lengths(const Tree& tree) {
    std::array<uint8_t, 256> lengths = {};
    if (tree.root == -1) {
        return lengths;
    }
    Node root = tree.nodes[tree.root];
    if (root.left_ind == -1 && root.right_ind == -1) {
        lengths[root.byte] = 1;
        return lengths;
    }
    else {
        walk_lengths(tree, tree.root, 0, lengths);
        return lengths;
    }
}

// canonical code for the compressor:
// go through bytes from shortest to longest, in byte-order for equal lengths
// first code is all zeros
// each next code is the previous one +1
// if length goes up, add zeros on the right until it's long enough

std::array<uint64_t, 256> make_codes(const std::array<uint8_t, 256>& lengths) {
    std::array<uint64_t, 256> codes = {};
    uint64_t curr = 0;
    for (int l = 1; l < 256; l++) {
        for (int b = 0; b < 256; b++) {
            if (lengths[b] == l) {
                codes[b] = curr;
                curr++;
            }
        }
        curr = curr << 1;
    }
    return codes;
}