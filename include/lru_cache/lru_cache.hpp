#pragma once

#include <list>
#include <unordered_map>
#include <utility>

namespace lru_cache {

    class LRUCache {
        private:
            int capacity;
            std::list<std::pair<int, int>> order; // front most recently used, back least recently used
            std::unordered_map<int, std::list<std::pair<int, int>>::iterator> index;

        public:
            LRUCache(int capacity) : capacity(capacity) {}

            int get(int key) {
                if (this->index.find(key) == this->index.end()) {
                    return -1; // Key not found
                } else {
                    // Move the accessed item to the front of the list
                    auto it = this->index[key];
                    this->order.splice(this->order.begin(), this->order, it);
                    return it->second; // Return the value
                }
            }

            void put(int key, int value) {
                if (this->index.find(key) != this->index.end()) {
                    // Key exists, update the value and move it to the front
                    auto it = this->index[key];
                    it->second = value;
                    this->order.splice(this->order.begin(), this->order, it);
                } else {
                    // Key does not exist, insert new key-value pair
                    if (this->order.size() >= this->capacity) {
                        // Cache is full, remove the least recently used item
                        auto lru = this->order.back();
                        this->index.erase(lru.first);
                        this->order.pop_back();
                    }
                    // Insert the new key-value pair at the front
                    this->order.emplace_front(key, value);
                    this->index[key] = this->order.begin();
                }
                // Placeholder implementation
            }

    };
} // namespace lru_cache
