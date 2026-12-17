#[=======================================================================[.rst:
test_fetch
----------

Standalone FetchContent smoke test verifying ``greatest.h`` retrieval for
``posix-wait``.
#]=======================================================================]

cmake_minimum_required(VERSION 3.14)
project(test_fetch)
include(FetchContent)
FetchContent_Declare(
    greatest
    GIT_REPOSITORY "https://github.com/SamuelMarks/greatest.git"
    GIT_TAG "master"
)
FetchContent_MakeAvailable(greatest)
message("Source dir: ${greatest_SOURCE_DIR}")
