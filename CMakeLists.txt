cmake_minimum_required(VERSION 3.14)
project(CustomArrayProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(include inline)

add_library(allocator STATIC src/allocator.cpp)
target_include_directories(allocator PUBLIC include)

add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE allocator)

# Google Test setup
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests test/test.cpp src/allocator.cpp)
target_link_libraries(tests PRIVATE GTest::gtest_main allocator)
target_include_directories(tests PRIVATE include inline)

include(GoogleTest)
gtest_discover_tests(tests)