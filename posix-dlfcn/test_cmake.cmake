#[=======================================================================[.rst:
test_cmake
----------

Standalone FetchContent smoke test verifying ``greatest.h`` retrieval for
``posix-dlfcn``.
#]=======================================================================]

cmake_minimum_required(VERSION 3.14)
project(test_greatest)
include(FetchContent)
FetchContent_Declare(
    greatest
    GIT_REPOSITORY "https://github.com/SamuelMarks/greatest.git"
    GIT_TAG "master"
)
FetchContent_MakeAvailable(greatest)
message(STATUS "greatest source dir: ${greatest_SOURCE_DIR}")
