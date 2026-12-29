#include <gtest/gtest.h>

#include <algorithm>
#include <chrono>
#include <cstdint>

#include "lru_cache/lru_cache.hpp"

using lru_cache::LRUCache;

TEST(LRUCacheTest, PutBelowCapacityRetainsAllItems) {
    LRUCache cache(3);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);

    EXPECT_EQ(cache.get(1), 10);
    EXPECT_EQ(cache.get(2), 20);
    EXPECT_EQ(cache.get(3), 30);
}

TEST(LRUCacheTest, PutAtCapacityEvictsLeastRecentlyInsertedItem) {
    LRUCache cache(3);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);
    cache.put(4, 40);
    cache.put(5, 50);

    EXPECT_EQ(cache.get(1), -1);
    EXPECT_EQ(cache.get(2), -1);
    EXPECT_EQ(cache.get(3), 30);
    EXPECT_EQ(cache.get(4), 40);
    EXPECT_EQ(cache.get(5), 50);
}

TEST(LRUCacheTest, PutExistingKeyUpdatesValueWithoutEviction) {
    LRUCache cache(2);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(1, 100);

    EXPECT_EQ(cache.get(1), 100);
    EXPECT_EQ(cache.get(2), 20);
}

TEST(LRUCacheTest, PutExistingKeyRefreshesRecency) {
    LRUCache cache(3);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);
    cache.put(1, 100);
    cache.put(4, 40);
    cache.put(5, 50);

    EXPECT_EQ(cache.get(2), -1);
    EXPECT_EQ(cache.get(3), -1);
    EXPECT_EQ(cache.get(1), 100);
    EXPECT_EQ(cache.get(4), 40);
    EXPECT_EQ(cache.get(5), 50);
}

TEST(LRUCacheTest, GetRefreshesRecency) {
    LRUCache cache(3);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);
    EXPECT_EQ(cache.get(1), 10);
    cache.put(4, 40);
    cache.put(5, 50);

    EXPECT_EQ(cache.get(2), -1);
    EXPECT_EQ(cache.get(3), -1);
    EXPECT_EQ(cache.get(1), 10);
    EXPECT_EQ(cache.get(4), 40);
    EXPECT_EQ(cache.get(5), 50);
}

TEST(LRUCacheTest, GetMissingKeyLeavesRecencyUnchanged) {
    LRUCache cache(2);

    cache.put(1, 10);
    cache.put(2, 20);
    EXPECT_EQ(cache.get(99), -1);
    cache.put(3, 30);

    EXPECT_EQ(cache.get(1), -1);
    EXPECT_EQ(cache.get(2), 20);
    EXPECT_EQ(cache.get(3), 30);
}

TEST(LRUCacheTest, CapacityOneRetainsOnlyMostRecentItem) {
    LRUCache cache(1);

    cache.put(1, 10);
    cache.put(1, 100);
    EXPECT_EQ(cache.get(1), 100);

    cache.put(2, 20);

    EXPECT_EQ(cache.get(1), -1);
    EXPECT_EQ(cache.get(2), 20);
}

namespace {

constexpr int kSmallCapacity = 64;
constexpr int kLargeCapacity = 8192;
constexpr int kOperationCount = 32768;
constexpr double kMaxSlowdown = 12.0;
using Clock = std::chrono::steady_clock;
using Seconds = std::chrono::duration<double>;

// Repeat each workload to reduce the effect of scheduling noise. Populate the
// cache before timing so the measurement covers only the operation under test.
template <typename Workload>
double BestElapsedTime(int capacity, Workload workload) {
    double best = Seconds::max().count();
    for (int trial = 0; trial < 3; ++trial) {
        LRUCache cache(capacity);
        for (int key = 0; key < capacity; ++key) {
            cache.put(key, key);
        }
        best = std::min(best, workload(cache, capacity));
    }
    return best;
}

// A 128x increase in capacity should have a modest impact on average operation
// time. The generous tolerance accommodates cache effects and timer noise.
template <typename Workload>
void ExpectConstantAverageTime(Workload workload) {
    const double small = BestElapsedTime(kSmallCapacity, workload);
    const double large = BestElapsedTime(kLargeCapacity, workload);
    EXPECT_LE(large, small * kMaxSlowdown)
        << "Small cache: " << small << " s, large cache: " << large << " s";
}

}  // namespace

TEST(LRUCacheComplexityTest, GetScalesWithConstantAverageTime) {
    ExpectConstantAverageTime([](LRUCache& cache, int capacity) {
        std::int64_t sum = 0;
        const auto start = Clock::now();
        for (int i = 0; i < kOperationCount; ++i) {
            sum += cache.get(i % capacity);
        }
        const auto elapsed = Clock::now() - start;

        const std::int64_t expected =
            static_cast<std::int64_t>(kOperationCount) * (capacity - 1) / 2;
        EXPECT_EQ(sum, expected);
        return Seconds(elapsed).count();
    });
}

TEST(LRUCacheComplexityTest, PutExistingKeyScalesWithConstantAverageTime) {
    ExpectConstantAverageTime([](LRUCache& cache, int capacity) {
        const auto start = Clock::now();
        for (int i = 0; i < kOperationCount; ++i) {
            cache.put(i % capacity, i);
        }
        const auto elapsed = Clock::now() - start;

        EXPECT_EQ(cache.get(0), kOperationCount - capacity);
        EXPECT_EQ(cache.get(capacity - 1), kOperationCount - 1);
        return Seconds(elapsed).count();
    });
}

TEST(LRUCacheComplexityTest, PutWithEvictionScalesWithConstantAverageTime) {
    ExpectConstantAverageTime([](LRUCache& cache, int capacity) {
        const auto start = Clock::now();
        for (int i = 0; i < kOperationCount; ++i) {
            cache.put(capacity + i, i);
        }
        const auto elapsed = Clock::now() - start;

        EXPECT_EQ(cache.get(kOperationCount - 1), -1);
        EXPECT_EQ(cache.get(kOperationCount), kOperationCount - capacity);
        EXPECT_EQ(cache.get(capacity + kOperationCount - 1), kOperationCount - 1);
        return Seconds(elapsed).count();
    });
}
