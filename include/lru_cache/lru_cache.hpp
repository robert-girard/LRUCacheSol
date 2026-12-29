#pragma once

namespace lru_cache {

class LRUCache {
    private:
        int capacity;

    public:
        LRUCache(int capacity) : capacity(capacity) {}
        int get(int key) {
            return -1; // Placeholder implementation
        }
        void put(int key, int value) {
            // Placeholder implementation
        }

}  // namespace lru_cache
