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
    URL https://raw.githubusercontent.com/SamuelMarks/greatest/master/greatest.h
    DOWNLOAD_NO_EXTRACT TRUE
)
FetchContent_MakeAvailable(greatest)
message(STATUS "greatest source dir: ${greatest_SOURCE_DIR}")
