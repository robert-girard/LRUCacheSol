find_package(benchmark CONFIG QUIET)
if(NOT TARGET benchmark::benchmark_main)
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(googlebenchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG v1.9.1
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googlebenchmark)
endif()

add_executable(lru_cache_benchmarks lru_cache_benchmark.cpp)
target_link_libraries(lru_cache_benchmarks PRIVATE LRUCache::lru_cache benchmark::benchmark_main)
