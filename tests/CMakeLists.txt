find_package(GTest CONFIG QUIET)
if(NOT TARGET GTest::gtest_main)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.2
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googletest)
endif()

add_executable(lru_cache_tests lru_cache_test.cpp)
target_link_libraries(lru_cache_tests PRIVATE LRUCache::lru_cache GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(lru_cache_tests DISCOVERY_MODE PRE_TEST)
