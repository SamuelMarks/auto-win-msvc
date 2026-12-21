
project(bsd-sys-queue LANGUAGES C)
if(NOT MSVC AND NOT (CMAKE_C_COMPILER_ID MATCHES "Watcom"))
    add_compile_definitions(_DEFAULT_SOURCE _XOPEN_SOURCE=700 _POSIX_C_SOURCE=200809L _DARWIN_C_SOURCE)
endif()

file(GLOB SOURCES "src/*.c")
if(SOURCES)
    add_library(bsd-sys-queue STATIC ${SOURCES})
    target_include_directories(bsd-sys-queue PUBLIC "include" "${CMAKE_CURRENT_SOURCE_DIR}/../bsd-sys-cdefs/include" "${CMAKE_CURRENT_SOURCE_DIR}/../include")
else()
    add_library(bsd-sys-queue INTERFACE)
    target_include_directories(bsd-sys-queue INTERFACE "include" "${CMAKE_CURRENT_SOURCE_DIR}/../bsd-sys-cdefs/include" "${CMAKE_CURRENT_SOURCE_DIR}/../include")
endif()

enable_testing()
if(NOT TARGET greatest::greatest)
    include(FetchContent)
    FetchContent_Declare(
        greatest
        GIT_REPOSITORY "https://github.com/SamuelMarks/greatest.git"
        GIT_TAG "master"
    )
    FetchContent_MakeAvailable(greatest)
endif()
file(GLOB TEST_SOURCES "tests/*.c")
add_executable(test_bsd-sys-queue ${TEST_SOURCES})
target_link_libraries(test_bsd-sys-queue PRIVATE greatest::greatest)
target_link_libraries(test_bsd-sys-queue PRIVATE bsd-sys-queue)
add_test(NAME test_bsd-sys-queue COMMAND test_bsd-sys-queue)
