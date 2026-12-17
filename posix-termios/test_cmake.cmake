#[=======================================================================[.rst:
test_cmake
----------

Standalone FetchContent smoke test verifying ``greatest.h`` retrieval for
``posix-termios``.
#]=======================================================================]

include(FetchContent)
FetchContent_Declare(
    greatest
    GIT_REPOSITORY "https://github.com/SamuelMarks/greatest.git"
    GIT_TAG "master"
)
FetchContent_MakeAvailable(greatest)
message(STATUS "greatest_SOURCE_DIR: ${greatest_SOURCE_DIR}")
