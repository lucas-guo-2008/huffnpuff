#include <vector>
#include <cassert>
#include <cstdint>
#include <iostream>

#include "tree.h"

int walk_tree(Tree& tree, int start_ind, int depth) {
    Node start = tree.nodes[start_ind];
    if (start.left_ind == -1 && start.right_ind == -1) {
        return depth*start.count;
    }
    else return walk_tree(tree, start.left_ind, depth+1) + walk_tree(tree, start.right_ind, depth+1);
}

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
    assert(tree1.nodes.size() == 7);
    assert(tree1.root == 6);
    assert(tree1.nodes[tree1.root].count == 8);

    for (Node n : tree1.nodes) {
        std::cout << "count: " << n.count << ", byte: " << n.byte << ", children: " << n.left_ind << " and " << n.right_ind << "\n";
    }

    std::cout << "\n\n";

    std::vector<uint8_t> test2 = {'a', 'b', 'r', 'a', 'c', 'a', 'd', 'a', 'b', 'r', 'a'};
    Tree tree2 = mktree(test2);

    for (Node j : tree2.nodes) {
        std::cout << "count: " << j.count << ", byte: " << j.byte << ", children: " << j.left_ind << " and " << j.right_ind << "\n";
    }
    
    std::cout << "root: " << tree2.root << "\n";
    std::cout << walk_tree(tree2, tree2.root, 0) << "\n";
    assert(walk_tree(tree2, tree2.root, 0) == 23);

    std::cout << "all passed!" << "\n";
}