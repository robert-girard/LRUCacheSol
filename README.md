# LRUCache

Starter project for a generic, header-only C++20 least recently used cache.
The cache API and implementation are pending.

## Requirements

- CMake 3.22 or newer
- Ninja
- A C++20 compiler (GCC or Clang)
- Git and network access for initial dependency downloads, unless GoogleTest and Google Benchmark are installed locally

## Build and test

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

Use the `release` or `sanitizers` preset in place of `debug` for optimized
builds or AddressSanitizer and UndefinedBehaviorSanitizer runs.

## Benchmarks

```sh
cmake --preset benchmarks
cmake --build --preset benchmarks
./build/benchmarks/benchmarks/lru_cache_benchmarks
```

The initial test is a header compilation smoke test and the benchmark is an
empty-loop baseline. Add cache behavior tests and operation benchmarks as the
implementation develops.

## Development

Enable clang-tidy with `cmake --preset debug -DLRU_CACHE_ENABLE_CLANG_TIDY=ON`
after installing clang-tidy. Format C++ sources with clang-format.

For a dependency-free configuration, use
`cmake --preset debug -B build/library -DLRU_CACHE_BUILD_TESTS=OFF`.
The header-only library target is available as `LRUCache::lru_cache`.
