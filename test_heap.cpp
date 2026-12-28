#include <random>
#include <vector>
#include <cassert>
#include <iostream>
#include "heap.h"

int main() {
    // manual testing
    Heap test;
    std::vector<int> vals = {5, 2, 1, 1, 2, 0};
    std::vector<uint64_t> ans = {0,1,1,2,2,5};
    for (std::size_t i = 0; i < vals.size(); i++) {
        Item t;
        t.count = vals[i];
        test.push(t);
    }
    for (std::size_t i = 0; i < ans.size(); i++) {
        assert(ans[i] == test.pop().count);
    }

    // testing randomly by pushing random counts, then popping and assert comparison
    // comparison: each is at least as big as the one before
    std::mt19937 gen(0);
    std::uniform_int_distribution<std::size_t> length_dist(0, 100);
    std::uniform_int_distribution<int> count_dist(0,100);
    std::size_t len;
    Item last, curr;
    for (int i = 0; i < 1000; i++) {
        // generate!
        len = length_dist(gen);
        Heap test;
        for (std::size_t j = 0; j < len; j++) {
            Item t;
            t.count = count_dist(gen);
            test.push(t);
        }

        // pop and compare!
        if (len != 0) {
            last = test.pop();
            for (std::size_t k = 0; k < len-1; k++) {
                curr = test.pop();
                assert(curr.count >= last.count);
                last = curr;
            }
        }
    }

    std::cout << "all passed!" << "\n";
}