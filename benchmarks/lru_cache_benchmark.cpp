#include <benchmark/benchmark.h>

#include "lru_cache/lru_cache.hpp"

// Replace this baseline with cache operations once the cache is implemented.
static void BM_Baseline(benchmark::State& state) {
    for (auto _ : state) {
        benchmark::ClobberMemory();
    }
}
BENCHMARK(BM_Baseline);
