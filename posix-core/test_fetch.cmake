#[=======================================================================[.rst:
test_fetch
----------

Standalone FetchContent smoke test verifying ``greatest.h`` retrieval for
``posix-core``.
#]=======================================================================]

cmake_minimum_required(VERSION 3.14)
project(test)
include(FetchContent)
FetchContent_Declare(
  greatest
  URL https://raw.githubusercontent.com/SamuelMarks/greatest/master/greatest.h
  DOWNLOAD_NO_EXTRACT TRUE
)
FetchContent_MakeAvailable(greatest)
message(STATUS "Greatest dir: ${greatest_SOURCE_DIR}")
