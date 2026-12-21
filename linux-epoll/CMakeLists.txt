cmake_minimum_required(VERSION 3.14)
project(linux-epoll VERSION 0.1.0 LANGUAGES C)

if(POLICY CMP0169)
    cmake_policy(SET CMP0169 OLD)
endif()

# Strict C89 Standard
set(CMAKE_C_STANDARD 90)
set(CMAKE_C_EXTENSIONS OFF)
if(NOT (CMAKE_C_COMPILER_ID MATCHES "Watcom"))
    set(CMAKE_C_STANDARD_REQUIRED ON)
endif()
if(NOT MSVC AND NOT (CMAKE_C_COMPILER_ID MATCHES "Watcom"))
    add_compile_definitions(_DEFAULT_SOURCE _XOPEN_SOURCE=700 _POSIX_C_SOURCE=200809L _DARWIN_C_SOURCE)
endif()

# --- Advanced Tooling & Strictest Compile Options ---
include(CheckCCompilerFlag)

# Valgrind memory check setup for CTest
find_program(MEMORYCHECK_COMMAND NAMES valgrind)
if(MEMORYCHECK_COMMAND)
    set(MEMORYCHECK_COMMAND_OPTIONS "--leak-check=full --show-leak-kinds=definite,indirect,possible --track-origins=yes -q --error-exitcode=1")
endif()

# Clang Static Analyzer via clang-tidy
find_program(CLANG_TIDY_EXE NAMES clang-tidy)
if(CLANG_TIDY_EXE)
    # set(CMAKE_C_CLANG_TIDY "${CLANG_TIDY_EXE};-checks=-*,clang-analyzer-*,bugprone-*;--warnings-as-errors=*")
endif()

if(MSVC)
    # Native MSVC Static Analyzer
    if(MSVC_VERSION GREATER_EQUAL 1400)
        check_c_compiler_flag("/analyze" HAS_MSVC_ANALYZE)
        if(HAS_MSVC_ANALYZE)
            # add_compile_options(/analyze)
        endif()
    endif()

    # AddressSanitizer and Security features for Modern MSVC
    if(MSVC_VERSION GREATER_EQUAL 1928)
        option(AUTO_WIN_MSVC_ASAN "Enable AddressSanitizer (ASAN)" OFF)
        if(AUTO_WIN_MSVC_ASAN)
            check_c_compiler_flag("/fsanitize=address" HAS_MSVC_ASAN)
            if(HAS_MSVC_ASAN)
                add_compile_options(/fsanitize=address /Zi)
                add_link_options(/DEBUG)
            endif()
        endif()
        check_c_compiler_flag("/guard:cf" HAS_GUARD_CF)
        if(HAS_GUARD_CF)
            add_compile_options(/guard:cf)
            add_link_options(/GUARD:CF)
        endif()
        check_c_compiler_flag("/sdl" HAS_SDL)
        if(HAS_SDL)
            add_compile_options(/sdl)
        endif()
    endif()
else()
    # Unix / Clang / MinGW / Cygwin ASan & UBSan checks
    # Usually enabled on Native Linux/macOS, often problematic on MinGW/Cygwin without DLL path setups
    option(AUTO_WIN_MSVC_ASAN "Enable AddressSanitizer (ASAN)" OFF)
    if(AUTO_WIN_MSVC_ASAN AND NOT WIN32 AND NOT CYGWIN AND NOT MINGW AND NOT EMSCRIPTEN AND NOT CMAKE_SYSTEM_NAME STREQUAL "DOS")
        check_c_compiler_flag("-fsanitize=address" HAS_ASAN)
        check_c_compiler_flag("-fsanitize=undefined" HAS_UBSAN)
        if(HAS_ASAN AND HAS_UBSAN)
            add_compile_options(-fsanitize=address -fsanitize=undefined)
            add_link_options(-fsanitize=address -fsanitize=undefined)
        endif()
    endif()
endif()
# ----------------------------------------------------


# Warnings and ASan
if(MSVC)
    if(CMAKE_C_FLAGS MATCHES "/W[0-4]")
        string(REGEX REPLACE "/W[0-4]" "/W4" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
    else()
        set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} /W4")
    endif()
    set(STRICT_C_FLAGS /WX )
elseif(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    set(STRICT_C_FLAGS -Wall -Wextra -Werror -pedantic -Wformat=2 -Wshadow -Wcast-qual -Wvla -Wpointer-arith -Wundef)
endif()

include(FetchContent)

if(WIN32 AND NOT CYGWIN AND (NOT MSVC OR MSVC_VERSION GREATER_EQUAL 1600))
    if(NOT COMMAND auto_win_msvc_transform_sources)
        include("${CMAKE_CURRENT_SOURCE_DIR}/../cmake/AutoWinMsvcTransform.cmake")
    endif()
    FetchContent_Declare(
        wepoll
        URL "https://github.com/piscisaureus/wepoll/archive/refs/tags/v1.5.8.zip"
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    FetchContent_MakeAvailable(wepoll)
    auto_win_msvc_transform_sources(
        OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/wepoll_gen"
        OUTPUT_VAR WEPOLL_TRANSFORMED_SOURCES
        SOURCES "${wepoll_SOURCE_DIR}/wepoll.c"
        INCLUDE_DIRS "${wepoll_SOURCE_DIR}"
    )
    add_library(wepoll STATIC ${WEPOLL_TRANSFORMED_SOURCES})
    set_target_properties(wepoll PROPERTIES COMPILE_OPTIONS "")
    set_target_properties(wepoll PROPERTIES DEFINE_SYMBOL "auto_win_msvc_export_lib_EXPORTS")
    set_target_properties(wepoll PROPERTIES C_STANDARD 99)
    target_compile_definitions(wepoll PRIVATE
        epoll_create=wepoll_raw_epoll_create
        epoll_create1=wepoll_raw_epoll_create1
        epoll_ctl=wepoll_raw_epoll_ctl
        epoll_wait=wepoll_raw_epoll_wait
        epoll_close=wepoll_raw_epoll_close
    )
    target_include_directories(wepoll PUBLIC $<BUILD_INTERFACE:${wepoll_SOURCE_DIR}> $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>)
    target_link_libraries(wepoll PUBLIC ws2_32)
endif()

if(NOT DEFINED AUTO_WIN_MSVC_BUILD_TESTING OR AUTO_WIN_MSVC_BUILD_TESTING)
if(NOT TARGET greatest::greatest)
FetchContent_Declare(
    greatest
    GIT_REPOSITORY "https://github.com/SamuelMarks/greatest.git"
    GIT_TAG "master"
)
FetchContent_MakeAvailable(greatest)
endif()
endif()

if(MSVC AND NOT CMAKE_HOST_WIN32 AND NOT CMAKE_NM)
    find_program(_AWM_HOST_NM NAMES llvm-nm x86_64-w64-mingw32-nm nm PATHS /opt/homebrew/opt/llvm/bin /usr/local/opt/llvm/bin)
    if(_AWM_HOST_NM)
        set(CMAKE_NM "${_AWM_HOST_NM}" CACHE FILEPATH "Path to nm" FORCE)
    endif()
endif()

add_library(linux-epoll src/linux-epoll.c src/sys_epoll.c)
set_target_properties(linux-epoll PROPERTIES DEFINE_SYMBOL "auto_win_msvc_export_lib_EXPORTS" WINDOWS_EXPORT_ALL_SYMBOLS ON)
target_compile_options(linux-epoll PRIVATE ${STRICT_C_FLAGS})
target_include_directories(linux-epoll PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include> $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>)
if(WIN32 AND NOT CYGWIN AND (NOT MSVC OR MSVC_VERSION GREATER_EQUAL 1600))
    target_link_libraries(linux-epoll PUBLIC wepoll ws2_32)
    target_include_directories(linux-epoll PUBLIC $<BUILD_INTERFACE:${wepoll_SOURCE_DIR}>)
endif()

if(NOT DEFINED AUTO_WIN_MSVC_BUILD_TESTING OR AUTO_WIN_MSVC_BUILD_TESTING)
enable_testing()
file(GLOB TEST_SOURCES "tests/*.c")
add_executable(test_linux-epoll ${TEST_SOURCES})
target_link_libraries(test_linux-epoll PRIVATE linux-epoll greatest::greatest)
target_compile_options(test_linux-epoll PRIVATE ${STRICT_C_FLAGS})
add_test(NAME test_linux-epoll COMMAND test_linux-epoll)
endif()
