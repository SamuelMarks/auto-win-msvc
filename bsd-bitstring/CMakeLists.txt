project(bsd-bitstring LANGUAGES C)

file(GLOB SOURCES "src/*.c")
add_library(bsd-bitstring STATIC ${SOURCES})
target_include_directories(bsd-bitstring PUBLIC "include" "${CMAKE_CURRENT_SOURCE_DIR}/../include")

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
add_executable(test_bsd-bitstring ${TEST_SOURCES})
target_link_libraries(test_bsd-bitstring PRIVATE greatest::greatest)
target_link_libraries(test_bsd-bitstring PRIVATE bsd-bitstring)
add_test(NAME test_bsd-bitstring COMMAND test_bsd-bitstring)
