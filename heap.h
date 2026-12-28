#pragma once

#include <stdexcept>
#include <vector>
#include <cstdint>
#include <utility>

struct Item {
    uint64_t count;
    int index;
};

struct Heap {
    std::vector<Item> heap;

    void push(Item it) {
        heap.push_back(it);
        int ind = static_cast<int>(heap.size()) - 1;
        int parent_ind = (ind - 1) / 2;
        while ((it.count < heap[parent_ind].count) && (ind > 0)) {
            std::swap(heap[ind], heap[parent_ind]);
            ind = parent_ind;
            parent_ind = (parent_ind - 1) / 2;
        }
    }

    Item pop() {
        if (heap.empty()) {
            throw std::runtime_error("cannot pop empty heap");
        }
        Item smallest = heap[0];
        heap[0] = heap[static_cast<int>(heap.size()) - 1];
        heap.pop_back();
        
        int ind = 0;
        int child_ind = 1;
        
        while (child_ind < static_cast<int>(heap.size())) {
            if ((child_ind+1 < static_cast<int>(heap.size())) && heap[child_ind+1].count < heap[child_ind].count) {
                child_ind++;
            }
            if (heap[ind].count > heap[child_ind].count) {
                std::swap(heap[ind], heap[child_ind]);
                ind = child_ind;
                child_ind = 2 * ind + 1;
            }
            else {
                break;
            }
        }

        return smallest;
    }

    int size() {
        return static_cast<int>(heap.size());
    }
};