# AutoWinMsvcTransform.cmake - Automated AST/CST Source Transformation via cdd-c
#
# Provides auto_win_msvc_transform_sources() to lower C99/C11/C23/GNU/BSD C
# constructs into MSVC- and OpenWatcom-compatible C out-of-tree at configure
# and build time using host-built cdd-c-transform, without modifying upstream
# source checkouts or applying .patch files.

set(_AWM_TRANSFORM_MODULE_DIR "${CMAKE_CURRENT_LIST_DIR}")

function(_auto_win_msvc_try_cdd_c_transform _cand _out_ok)
    set(${_out_ok} FALSE PARENT_SCOPE)
    if(NOT "${_cand}" STREQUAL "" AND EXISTS "${_cand}" AND NOT IS_DIRECTORY "${_cand}")
        execute_process(
            COMMAND "${_cand}" --help
            RESULT_VARIABLE _try_rc
            OUTPUT_QUIET
            ERROR_QUIET
        )
        if(_try_rc EQUAL 0)
            set(${_out_ok} TRUE PARENT_SCOPE)
        endif()
    endif()
endfunction()

function(_auto_win_msvc_find_local_cdd_c_source _out_src)
    set(${_out_src} "" PARENT_SCOPE)
    get_filename_component(_awm_root "${_AWM_TRANSFORM_MODULE_DIR}/.." REALPATH)
    set(_src_candidates "")
    if(DEFINED CDD_C_SOURCE_DIR AND NOT "${CDD_C_SOURCE_DIR}" STREQUAL "")
        list(APPEND _src_candidates "${CDD_C_SOURCE_DIR}")
    endif()
    if(DEFINED ENV{CDD_C_SOURCE_DIR} AND NOT "$ENV{CDD_C_SOURCE_DIR}" STREQUAL "")
        list(APPEND _src_candidates "$ENV{CDD_C_SOURCE_DIR}")
    endif()
    list(APPEND _src_candidates
        "${_awm_root}/../cdd-openapi-test-harness/cdd-c"
        "${_awm_root}/../cdd-c"
        "${CMAKE_SOURCE_DIR}/../cdd-openapi-test-harness/cdd-c"
        "${CMAKE_SOURCE_DIR}/../cdd-c"
        "${CMAKE_BINARY_DIR}/_awm_host_cdd_c/src"
    )
    foreach(_sc IN LISTS _src_candidates)
        if(EXISTS "${_sc}")
            get_filename_component(_sc_abs "${_sc}" REALPATH)
            if(EXISTS "${_sc_abs}/CMakeLists.txt" AND EXISTS "${_sc_abs}/include/cdd_cst_transform.h")
                set(${_out_src} "${_sc_abs}" PARENT_SCOPE)
                return()
            endif()
        endif()
    endforeach()
endfunction()

function(_auto_win_msvc_is_bootstrapped_cdd_stale _bin_path _cdd_src _out_stale)
    set(${_out_stale} FALSE PARENT_SCOPE)
    if("${_bin_path}" STREQUAL "" OR "${_cdd_src}" STREQUAL "")
        return()
    endif()
    if(NOT EXISTS "${_bin_path}" OR NOT EXISTS "${_cdd_src}")
        return()
    endif()
    file(TO_CMAKE_PATH "${_bin_path}" _bin_norm)
    string(FIND "${_bin_norm}" "/_awm_host_cdd_c/build/" _host_pos)
    if(_host_pos EQUAL -1)
        return()
    endif()
    file(GLOB_RECURSE _cdd_inputs
        "${_cdd_src}/src/*"
        "${_cdd_src}/include/*"
    )
    list(APPEND _cdd_inputs "${_cdd_src}/CMakeLists.txt")
    foreach(_inp IN LISTS _cdd_inputs)
        if(EXISTS "${_inp}" AND NOT IS_DIRECTORY "${_inp}")
            if("${_inp}" IS_NEWER_THAN "${_bin_path}")
                set(${_out_stale} TRUE PARENT_SCOPE)
                return()
            endif()
        endif()
    endforeach()
endfunction()

function(_auto_win_msvc_resolve_cdd_c_transform _out_exe)
    get_filename_component(_awm_root "${_AWM_TRANSFORM_MODULE_DIR}/.." REALPATH)
    _auto_win_msvc_find_local_cdd_c_source(_cdd_src)
    set(_force_rebuild_host_cdd FALSE)

    if(DEFINED CDD_C_TRANSFORM_EXECUTABLE AND NOT "${CDD_C_TRANSFORM_EXECUTABLE}" STREQUAL "")
        _auto_win_msvc_is_bootstrapped_cdd_stale("${CDD_C_TRANSFORM_EXECUTABLE}" "${_cdd_src}" _cached_stale)
        if(_cached_stale)
            message(STATUS "[auto-win-msvc] Cached bootstrapped cdd-c-transform is older than ${_cdd_src}; rebuilding")
            set(_force_rebuild_host_cdd TRUE)
        else()
            _auto_win_msvc_try_cdd_c_transform("${CDD_C_TRANSFORM_EXECUTABLE}" _cached_ok)
            if(_cached_ok)
                set(${_out_exe} "${CDD_C_TRANSFORM_EXECUTABLE}" PARENT_SCOPE)
                return()
            endif()
        endif()
    endif()

    if(NOT _force_rebuild_host_cdd AND DEFINED ENV{CDD_C_TRANSFORM_EXECUTABLE} AND NOT "$ENV{CDD_C_TRANSFORM_EXECUTABLE}" STREQUAL "")
        _auto_win_msvc_is_bootstrapped_cdd_stale("$ENV{CDD_C_TRANSFORM_EXECUTABLE}" "${_cdd_src}" _env_stale)
        if(_env_stale)
            set(_force_rebuild_host_cdd TRUE)
        else()
            _auto_win_msvc_try_cdd_c_transform("$ENV{CDD_C_TRANSFORM_EXECUTABLE}" _env_ok)
            if(_env_ok)
                set(CDD_C_TRANSFORM_EXECUTABLE "$ENV{CDD_C_TRANSFORM_EXECUTABLE}" CACHE FILEPATH "Host cdd-c-transform executable" FORCE)
                set(${_out_exe} "$ENV{CDD_C_TRANSFORM_EXECUTABLE}" PARENT_SCOPE)
                return()
            endif()
        endif()
    endif()

    foreach(_host_cached
        "${CMAKE_BINARY_DIR}/_awm_host_cdd_c/build/cdd-c-transform"
        "${CMAKE_BINARY_DIR}/_awm_host_cdd_c/build/cdd-c-transform.exe"
        "${CMAKE_BINARY_DIR}/_awm_host_cdd_c/build/Release/cdd-c-transform.exe"
    )
        if(EXISTS "${_host_cached}")
            _auto_win_msvc_is_bootstrapped_cdd_stale("${_host_cached}" "${_cdd_src}" _host_stale)
            if(_host_stale)
                message(STATUS "[auto-win-msvc] Bootstrapped ${_host_cached} is older than ${_cdd_src}; rebuilding")
                set(_force_rebuild_host_cdd TRUE)
                break()
            endif()
        endif()
    endforeach()

    if(NOT _force_rebuild_host_cdd)
        set(_candidates
            "${CMAKE_BINARY_DIR}/_awm_host_cdd_c/build/cdd-c-transform"
            "${CMAKE_BINARY_DIR}/_awm_host_cdd_c/build/cdd-c-transform.exe"
            "${CMAKE_BINARY_DIR}/_awm_host_cdd_c/build/Release/cdd-c-transform.exe"
            "${_awm_root}/../cdd-openapi-test-harness/cdd-c/build_clang/cdd-c-transform"
            "${_awm_root}/../cdd-openapi-test-harness/cdd-c/build_clang/cdd-c-transform.exe"
            "${_awm_root}/../cdd-openapi-test-harness/cdd-c/build_gcc/cdd-c-transform"
            "${_awm_root}/../cdd-openapi-test-harness/cdd-c/build_gcc/cdd-c-transform.exe"
            "${_awm_root}/../cdd-openapi-test-harness/cdd-c/build/cdd-c-transform"
            "${_awm_root}/../cdd-openapi-test-harness/cdd-c/build/cdd-c-transform.exe"
            "${_awm_root}/../cdd-openapi-test-harness/cdd-c/build/Release/cdd-c-transform.exe"
            "${_awm_root}/../cdd-openapi-test-harness/cdd-c/build_host/cdd-c-transform"
            "${_awm_root}/../cdd-openapi-test-harness/cdd-c/build_host/cdd-c-transform.exe"
            "${_awm_root}/../cdd-c/build_clang/cdd-c-transform"
            "${_awm_root}/../cdd-c/build_clang/cdd-c-transform.exe"
            "${_awm_root}/../cdd-c/build_gcc/cdd-c-transform"
            "${_awm_root}/../cdd-c/build_gcc/cdd-c-transform.exe"
            "${_awm_root}/../cdd-c/build/cdd-c-transform"
            "${_awm_root}/../cdd-c/build/cdd-c-transform.exe"
            "${_awm_root}/../cdd-c/build/Release/cdd-c-transform.exe"
            "${CMAKE_SOURCE_DIR}/../cdd-openapi-test-harness/cdd-c/build_clang/cdd-c-transform"
            "${CMAKE_SOURCE_DIR}/../cdd-openapi-test-harness/cdd-c/build_clang/cdd-c-transform.exe"
            "${CMAKE_SOURCE_DIR}/../cdd-openapi-test-harness/cdd-c/build_gcc/cdd-c-transform"
            "${CMAKE_SOURCE_DIR}/../cdd-openapi-test-harness/cdd-c/build_gcc/cdd-c-transform.exe"
            "${CMAKE_SOURCE_DIR}/../cdd-openapi-test-harness/cdd-c/build/cdd-c-transform"
            "${CMAKE_SOURCE_DIR}/../cdd-openapi-test-harness/cdd-c/build/cdd-c-transform.exe"
            "${CMAKE_SOURCE_DIR}/../cdd-c/build_clang/cdd-c-transform"
            "${CMAKE_SOURCE_DIR}/../cdd-c/build_clang/cdd-c-transform.exe"
            "${CMAKE_SOURCE_DIR}/../cdd-c/build_gcc/cdd-c-transform"
            "${CMAKE_SOURCE_DIR}/../cdd-c/build_gcc/cdd-c-transform.exe"
            "${CMAKE_SOURCE_DIR}/../cdd-c/build/cdd-c-transform"
            "${CMAKE_SOURCE_DIR}/../cdd-c/build/cdd-c-transform.exe"
        )
        find_program(_path_cdd NAMES cdd-c-transform NO_CACHE)
        if(_path_cdd)
            list(APPEND _candidates "${_path_cdd}")
        endif()

        foreach(_cand IN LISTS _candidates)
            get_filename_component(_cand_abs "${_cand}" ABSOLUTE)
            _auto_win_msvc_try_cdd_c_transform("${_cand_abs}" _cand_ok)
            if(_cand_ok)
                set(CDD_C_TRANSFORM_EXECUTABLE "${_cand_abs}" CACHE FILEPATH "Host cdd-c-transform executable" FORCE)
                set(${_out_exe} "${_cand_abs}" PARENT_SCOPE)
                return()
            endif()
        endforeach()
    endif()

    # Bootstrap or refresh a native host build of cdd-c-transform
    if("${_cdd_src}" STREQUAL "")
        set(_cdd_src "${CMAKE_BINARY_DIR}/_awm_host_cdd_c/src")
        find_package(Git REQUIRED)
        file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/_awm_host_cdd_c")
        execute_process(
            COMMAND "${GIT_EXECUTABLE}" clone --depth 1 --branch master "https://github.com/SamuelMarks/cdd-c.git" "${_cdd_src}"
            RESULT_VARIABLE _clone_rc
        )
        if(NOT _clone_rc EQUAL 0)
            message(FATAL_ERROR "Failed to clone cdd-c for host cdd-c-transform bootstrap (${_clone_rc})")
        endif()
    endif()

    set(_host_bld "${CMAKE_BINARY_DIR}/_awm_host_cdd_c/build")
    file(MAKE_DIRECTORY "${_host_bld}")
    message(STATUS "[auto-win-msvc] Bootstrapping host cdd-c-transform from ${_cdd_src}")
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E env
            --unset=CC
            --unset=CXX
            --unset=CFLAGS
            --unset=CXXFLAGS
            --unset=LDFLAGS
            --unset=RC
            --unset=AR
            --unset=RANLIB
            --unset=CMAKE_TOOLCHAIN_FILE
            "${CMAKE_COMMAND}"
            -S "${_cdd_src}"
            -B "${_host_bld}"
            -DCMAKE_BUILD_TYPE=Release
            -DCDD_C_TRANSFORMER_ONLY=ON
            -DBUILD_TESTING=OFF
            -DC_CDD_INSTALL=OFF
        RESULT_VARIABLE _cfg_rc
    )
    if(NOT _cfg_rc EQUAL 0)
        message(FATAL_ERROR "Host cdd-c-transform CMake configure failed (${_cfg_rc})")
    endif()

    execute_process(
        COMMAND "${CMAKE_COMMAND}" --build "${_host_bld}" --target cdd-c-transform --config Release --parallel
        RESULT_VARIABLE _bld_rc
    )
    if(NOT _bld_rc EQUAL 0)
        message(FATAL_ERROR "Host cdd-c-transform CMake build failed (${_bld_rc})")
    endif()

    foreach(_built_cand
        "${_host_bld}/cdd-c-transform"
        "${_host_bld}/cdd-c-transform.exe"
        "${_host_bld}/Release/cdd-c-transform.exe"
    )
        _auto_win_msvc_try_cdd_c_transform("${_built_cand}" _built_ok)
        if(_built_ok)
            set(CDD_C_TRANSFORM_EXECUTABLE "${_built_cand}" CACHE FILEPATH "Host cdd-c-transform executable" FORCE)
            set(${_out_exe} "${_built_cand}" PARENT_SCOPE)
            return()
        endif()
    endforeach()

    message(FATAL_ERROR "Bootstrapped cdd-c-transform binary not runnable in ${_host_bld}")
endfunction()

function(_auto_win_msvc_write_fallback_cdd_int128 _dest_hdr)
    file(WRITE "${_dest_hdr}"
"/* cdd_int128.h - Self-contained C89 128-bit integer fallback companion */\n"
"#ifndef CDD_INT128_H\n"
"#define CDD_INT128_H\n"
"\n"
"#include <stddef.h>\n"
"#if defined(_MSC_VER) && _MSC_VER < 1600\n"
"typedef __int32 int32_t;\n"
"typedef unsigned __int32 uint32_t;\n"
"typedef __int64 int64_t;\n"
"typedef unsigned __int64 uint64_t;\n"
"#else\n"
"#include <stdint.h>\n"
"#endif\n"
"\n"
"#ifdef __cplusplus\n"
"extern \"C\" {\n"
"#endif\n"
"\n"
"#ifndef CDD_INT128_INLINE\n"
"#if defined(_MSC_VER) || defined(__WATCOMC__)\n"
"#define CDD_INT128_INLINE __inline\n"
"#elif defined(__GNUC__) || defined(__clang__)\n"
"#define CDD_INT128_INLINE __inline__ __attribute__((__unused__))\n"
"#else\n"
"#define CDD_INT128_INLINE\n"
"#endif\n"
"#endif\n"
"\n"
"#ifndef CDD_C_ERROR_T_DEFINED\n"
"#define CDD_C_ERROR_T_DEFINED\n"
"typedef int cdd_c_error_t;\n"
"#define CDD_C_SUCCESS 0\n"
"#define CDD_C_ERROR_INVALID_ARGUMENT 1\n"
"#endif\n"
"\n"
"#ifndef CDD_INT128_TYPES_DEFINED\n"
"#define CDD_INT128_TYPES_DEFINED\n"
"typedef struct __cdd_uint128 { uint64_t low; uint64_t high; } cdd_uint128_t;\n"
"typedef struct __cdd_int128 { uint64_t low; int64_t high; } cdd_int128_t;\n"
"#endif\n"
"\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_make_uint128(uint64_t high, uint64_t low, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->high = high; out->low = low; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_make_int128(int64_t high, uint64_t low, cdd_int128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->high = high; out->low = low; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint64_to_uint128(uint64_t val, cdd_uint128_t *out) {\n"
"  return cdd_make_uint128(0, val, out);\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int64_to_int128(int64_t val, cdd_int128_t *out) {\n"
"  return cdd_make_int128(val < 0 ? (int64_t)-1 : (int64_t)0, (uint64_t)val, out);\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_to_uint64(cdd_uint128_t val, uint64_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  *out = val.low; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_to_int64(cdd_int128_t val, int64_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  *out = (int64_t)val.low; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_add(cdd_uint128_t a, cdd_uint128_t b, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = a.low + b.low;\n"
"  out->high = a.high + b.high + (out->low < a.low ? 1U : 0U);\n"
"  return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_add(cdd_int128_t a, cdd_int128_t b, cdd_int128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = a.low + b.low;\n"
"  out->high = a.high + b.high + (out->low < a.low ? 1 : 0);\n"
"  return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_sub(cdd_uint128_t a, cdd_uint128_t b, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = a.low - b.low;\n"
"  out->high = a.high - b.high - (a.low < b.low ? 1U : 0U);\n"
"  return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_sub(cdd_int128_t a, cdd_int128_t b, cdd_int128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = a.low - b.low;\n"
"  out->high = a.high - b.high - (a.low < b.low ? 1 : 0);\n"
"  return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_mul(cdd_uint128_t a, cdd_uint128_t b, cdd_uint128_t *out) {\n"
"  uint64_t a_lo, a_hi, b_lo, b_hi, p00, p01, p10, p11, mid1, mid2, carry;\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  a_lo = a.low & 0xFFFFFFFFU; a_hi = a.low >> 32;\n"
"  b_lo = b.low & 0xFFFFFFFFU; b_hi = b.low >> 32;\n"
"  p00 = a_lo * b_lo; p01 = a_lo * b_hi; p10 = a_hi * b_lo; p11 = a_hi * b_hi;\n"
"  mid1 = p01 + (p00 >> 32); mid2 = mid1 + p10;\n"
"  carry = (mid2 < mid1) ? (uint64_t)1 : (uint64_t)0;\n"
"  out->low = (mid2 << 32) | (p00 & 0xFFFFFFFFU);\n"
"  out->high = a.high * b.low + a.low * b.high + p11 + (mid2 >> 32) + (carry << 32);\n"
"  return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_mul(cdd_int128_t a, cdd_int128_t b, cdd_int128_t *out) {\n"
"  cdd_uint128_t ua, ub, uo; cdd_c_error_t rc;\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  ua.low = a.low; ua.high = (uint64_t)a.high; ub.low = b.low; ub.high = (uint64_t)b.high;\n"
"  rc = cdd_uint128_mul(ua, ub, &uo); out->low = uo.low; out->high = (int64_t)uo.high; return rc;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_shl(cdd_uint128_t a, unsigned int s, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  s &= 127U;\n"
"  if (s == 0U) { *out = a; } else if (s < 64U) { out->high = (a.high << s) | (a.low >> (64U - s)); out->low = a.low << s; }\n"
"  else { out->high = a.low << (s - 64U); out->low = 0; }\n"
"  return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_shr(cdd_uint128_t a, unsigned int s, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  s &= 127U;\n"
"  if (s == 0U) { *out = a; } else if (s < 64U) { out->low = (a.low >> s) | (a.high << (64U - s)); out->high = a.high >> s; }\n"
"  else { out->low = a.high >> (s - 64U); out->high = 0; }\n"
"  return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_shl(cdd_int128_t a, unsigned int s, cdd_int128_t *out) {\n"
"  cdd_uint128_t ua, uo; cdd_c_error_t rc;\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  ua.low = a.low; ua.high = (uint64_t)a.high;\n"
"  rc = cdd_uint128_shl(ua, s, &uo); out->low = uo.low; out->high = (int64_t)uo.high; return rc;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_shr(cdd_int128_t a, unsigned int s, cdd_int128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  s &= 127U;\n"
"  if (s == 0U) { *out = a; } else {\n"
"    uint64_t fill = (uint64_t)0 - ((uint64_t)a.high >> 63);\n"
"    if (s < 64U) { out->low = (a.low >> s) | ((uint64_t)a.high << (64U - s)); out->high = (int64_t)((((uint64_t)a.high ^ fill) >> s) ^ fill); }\n"
"    else { out->low = (((uint64_t)a.high ^ fill) >> (s - 64U)) ^ fill; out->high = (int64_t)fill; }\n"
"  }\n"
"  return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_and(cdd_uint128_t a, cdd_uint128_t b, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = a.low & b.low; out->high = a.high & b.high; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_and(cdd_int128_t a, cdd_int128_t b, cdd_int128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = a.low & b.low; out->high = a.high & b.high; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_or(cdd_uint128_t a, cdd_uint128_t b, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = a.low | b.low; out->high = a.high | b.high; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_or(cdd_int128_t a, cdd_int128_t b, cdd_int128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = a.low | b.low; out->high = a.high | b.high; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_xor(cdd_uint128_t a, cdd_uint128_t b, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = a.low ^ b.low; out->high = a.high ^ b.high; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_xor(cdd_int128_t a, cdd_int128_t b, cdd_int128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = a.low ^ b.low; out->high = a.high ^ b.high; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_not(cdd_uint128_t a, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = ~a.low; out->high = ~a.high; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_not(cdd_int128_t a, cdd_int128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = ~a.low; out->high = ~a.high; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_neg(cdd_uint128_t a, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = ~a.low + (uint64_t)1; out->high = ~a.high + (out->low == 0 ? (uint64_t)1 : (uint64_t)0); return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_neg(cdd_int128_t a, cdd_int128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  out->low = ~a.low + (uint64_t)1; out->high = (int64_t)((uint64_t)(~a.high) + (out->low == 0 ? (uint64_t)1 : (uint64_t)0)); return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_cmp(cdd_uint128_t a, cdd_uint128_t b, int *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  *out = (a.high != b.high) ? (a.high < b.high ? -1 : 1) : ((a.low != b.low) ? (a.low < b.low ? -1 : 1) : 0); return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_cmp(cdd_int128_t a, cdd_int128_t b, int *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  *out = (a.high != b.high) ? (a.high < b.high ? -1 : 1) : ((a.low != b.low) ? (a.low < b.low ? -1 : 1) : 0); return CDD_C_SUCCESS;\n"
"}\n"
"#ifdef __cplusplus\n"
"}\n"
"#endif\n"
"#endif /* CDD_INT128_H */\n"
    )
endfunction()

function(_auto_win_msvc_stage_cdd_int128 _out_dir _cdd_bin)
    if(EXISTS "${_out_dir}/cdd_int128.h" AND EXISTS "${_out_dir}/c_cdd/no_discard.h" AND EXISTS "${_out_dir}/c_cdd_export.h")
        return()
    endif()
    set(_cdd_inc "")
    get_filename_component(_bin_dir "${_cdd_bin}" DIRECTORY)
    foreach(_rel ".." "../.." "../../..")
        get_filename_component(_cand_root "${_bin_dir}/${_rel}" ABSOLUTE)
        if(EXISTS "${_cand_root}/include/cdd_int128.h")
            set(_cdd_inc "${_cand_root}/include")
            break()
        endif()
    endforeach()
    if("${_cdd_inc}" STREQUAL "")
        _auto_win_msvc_find_local_cdd_c_source(_local_src)
        if(NOT "${_local_src}" STREQUAL "" AND EXISTS "${_local_src}/include/cdd_int128.h")
            set(_cdd_inc "${_local_src}/include")
        endif()
    endif()
    if(NOT "${_cdd_inc}" STREQUAL "" AND EXISTS "${_cdd_inc}/cdd_int128.h")
        file(COPY "${_cdd_inc}/cdd_int128.h" DESTINATION "${_out_dir}")
        if(EXISTS "${_cdd_inc}/cdd_c_error.h")
            file(COPY "${_cdd_inc}/cdd_c_error.h" DESTINATION "${_out_dir}")
        endif()
        if(EXISTS "${_cdd_inc}/c_cdd/int128.h")
            file(MAKE_DIRECTORY "${_out_dir}/c_cdd")
            file(COPY "${_cdd_inc}/c_cdd/int128.h" DESTINATION "${_out_dir}/c_cdd")
        endif()
        if(EXISTS "${_cdd_inc}/c_cdd/int128_math.h")
            file(MAKE_DIRECTORY "${_out_dir}/c_cdd")
            file(COPY "${_cdd_inc}/c_cdd/int128_math.h" DESTINATION "${_out_dir}/c_cdd")
        endif()
        if(EXISTS "${_cdd_inc}/c_cdd/no_discard.h")
            file(MAKE_DIRECTORY "${_out_dir}/c_cdd")
            file(COPY "${_cdd_inc}/c_cdd/no_discard.h" DESTINATION "${_out_dir}/c_cdd")
        endif()
        if(NOT EXISTS "${_out_dir}/c_cdd_export.h")
            file(WRITE "${_out_dir}/c_cdd_export.h" "/** @file c_cdd_export.h\n * @brief Header-only export stub for staged cdd_int128.h.\n */\n#ifndef C_CDD_EXPORT\n#define C_CDD_EXPORT\n#endif\n")
        endif()
        if(EXISTS "${_cdd_inc}/msvc/stdint.h")
            file(MAKE_DIRECTORY "${_out_dir}/msvc")
            file(COPY "${_cdd_inc}/msvc/stdint.h" DESTINATION "${_out_dir}/msvc")
        endif()
    else()
        _auto_win_msvc_write_fallback_cdd_int128("${_out_dir}/cdd_int128.h")
    endif()
endfunction()

function(auto_win_msvc_transform_sources)
    cmake_parse_arguments(TRANSFORM
        "TRANSFORM_HEADERS"
        "OUTPUT_DIR;OUTPUT_VAR;RENAME_MAIN;SOURCE_ROOT;ROOT_DIR"
        "SOURCES;INCLUDE_DIRS;EXTRA_ARGS"
        ${ARGN}
    )

    if(NOT TRANSFORM_OUTPUT_DIR)
        set(TRANSFORM_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/src_gen")
    endif()
    if(NOT TRANSFORM_OUTPUT_VAR)
        set(TRANSFORM_OUTPUT_VAR "TRANSFORMED_SOURCES")
    endif()

    _auto_win_msvc_resolve_cdd_c_transform(_cdd_bin)

    if(CMAKE_SYSTEM_NAME STREQUAL "DOS" OR CMAKE_C_COMPILER_ID MATCHES "Watcom")
        set(_target_flag "--target-msvc=watcom")
    elseif(MSVC AND MSVC_VERSION LESS 1928)
        set(_target_flag "--target-msvc=legacy")
    elseif(MSVC)
        set(_target_flag "--target-msvc=modern")
    else()
        set(_target_flag "--target-msvc=iso-c99")
    endif()

    set(_root_dir "")
    if(TRANSFORM_SOURCE_ROOT)
        if(EXISTS "${TRANSFORM_SOURCE_ROOT}")
            get_filename_component(_root_dir "${TRANSFORM_SOURCE_ROOT}" REALPATH)
        else()
            get_filename_component(_root_dir "${TRANSFORM_SOURCE_ROOT}" ABSOLUTE)
        endif()
    elseif(TRANSFORM_ROOT_DIR)
        if(EXISTS "${TRANSFORM_ROOT_DIR}")
            get_filename_component(_root_dir "${TRANSFORM_ROOT_DIR}" REALPATH)
        else()
            get_filename_component(_root_dir "${TRANSFORM_ROOT_DIR}" ABSOLUTE)
        endif()
    endif()

    set(_eff_inc_dirs "")
    foreach(_inc_dir IN LISTS TRANSFORM_INCLUDE_DIRS)
        if(EXISTS "${_inc_dir}")
            get_filename_component(_inc_abs "${_inc_dir}" REALPATH)
            list(APPEND _eff_inc_dirs "${_inc_abs}")
        else()
            get_filename_component(_inc_abs "${_inc_dir}" ABSOLUTE)
            if(EXISTS "${_inc_abs}")
                get_filename_component(_inc_abs "${_inc_abs}" REALPATH)
                list(APPEND _eff_inc_dirs "${_inc_abs}")
            endif()
        endif()
    endforeach()

    if(NOT "${_root_dir}" STREQUAL "")
        if(EXISTS "${_root_dir}")
            list(APPEND _eff_inc_dirs "${_root_dir}")
        endif()
        if(EXISTS "${_root_dir}/include"
           AND NOT (EXISTS "${_root_dir}/include/stdlib.h"
                    AND EXISTS "${_root_dir}/include/stdio.h"))
            get_filename_component(_root_inc_real "${_root_dir}/include" REALPATH)
            list(APPEND _eff_inc_dirs "${_root_inc_real}")
        endif()
    elseif(NOT _eff_inc_dirs)
        foreach(_src IN LISTS TRANSFORM_SOURCES)
            if(EXISTS "${_src}")
                get_filename_component(_src_abs "${_src}" REALPATH)
            else()
                get_filename_component(_src_abs "${_src}" ABSOLUTE)
            endif()
            get_filename_component(_src_dir "${_src_abs}" DIRECTORY)
            get_filename_component(_repo_dir "${_src_dir}" DIRECTORY)
            if(EXISTS "${_repo_dir}/include/platform.h")
                get_filename_component(_repo_inc_real "${_repo_dir}/include" REALPATH)
                list(APPEND _eff_inc_dirs "${_repo_inc_real}")
                break()
            endif()
        endforeach()
    endif()
    if(_eff_inc_dirs)
        list(REMOVE_DUPLICATES _eff_inc_dirs)
    endif()

    set(_common_args "${_target_flag}" "--with-auto-win-msvc")
    foreach(_inc_abs IN LISTS _eff_inc_dirs)
        list(APPEND _common_args "-I" "${_inc_abs}")
    endforeach()
    if(TRANSFORM_RENAME_MAIN)
        list(APPEND _common_args "--rename-main" "${TRANSFORM_RENAME_MAIN}")
    endif()
    if(TRANSFORM_EXTRA_ARGS)
        list(APPEND _common_args ${TRANSFORM_EXTRA_ARGS})
    endif()

    file(MAKE_DIRECTORY "${TRANSFORM_OUTPUT_DIR}")
    set(_transformed_hdr_outputs "")

    # Transform headers out-of-tree when requested or when flat include dirs are supplied
    if("${_root_dir}" STREQUAL "")
        if(_eff_inc_dirs)
            set(_inc_gen_dir "${TRANSFORM_OUTPUT_DIR}/include")
            file(MAKE_DIRECTORY "${_inc_gen_dir}")
            foreach(_inc_abs IN LISTS _eff_inc_dirs)
                file(GLOB _repo_hdrs "${_inc_abs}/*.h")
                list(FILTER _repo_hdrs EXCLUDE REGEX "\\.src\\.h$")
                foreach(_hdr_path IN LISTS _repo_hdrs)
                    get_filename_component(_hdr "${_hdr_path}" NAME)
                    execute_process(
                        COMMAND "${_cdd_bin}" ${_common_args} "${_hdr_path}" -o "${_inc_gen_dir}/${_hdr}"
                        RESULT_VARIABLE _hdr_res
                    )
                    if(NOT _hdr_res EQUAL 0)
                        message(FATAL_ERROR "auto_win_msvc_transform_sources failed (${_hdr_res}) on header ${_hdr_path}")
                    endif()
                    list(APPEND _transformed_hdr_outputs "${_inc_gen_dir}/${_hdr}")
                endforeach()
            endforeach()
            include_directories(BEFORE "${_inc_gen_dir}")
        endif()
    elseif(TRANSFORM_TRANSFORM_HEADERS)
        include_directories(BEFORE "${TRANSFORM_OUTPUT_DIR}")
        foreach(_inc_abs IN LISTS _eff_inc_dirs)
            string(FIND "${_inc_abs}/" "${_root_dir}/" _in_root_pos)
            if(_in_root_pos EQUAL 0)
                file(GLOB _repo_hdrs "${_inc_abs}/*.h")
                list(FILTER _repo_hdrs EXCLUDE REGEX "\\.src\\.h$")
                if(_repo_hdrs)
                    execute_process(
                        COMMAND "${_cdd_bin}" ${_common_args}
                            --transform-local-includes
                            --root-dir "${_root_dir}"
                            --out-dir "${TRANSFORM_OUTPUT_DIR}"
                            ${_repo_hdrs}
                        RESULT_VARIABLE _hdr_res
                    )
                    if(NOT _hdr_res EQUAL 0)
                        message(FATAL_ERROR "auto_win_msvc_transform_sources failed (${_hdr_res}) on headers in ${_inc_abs}")
                    endif()
                    foreach(_hdr_path IN LISTS _repo_hdrs)
                        file(RELATIVE_PATH _rel_hdr "${_root_dir}" "${_hdr_path}")
                        list(APPEND _transformed_hdr_outputs "${TRANSFORM_OUTPUT_DIR}/${_rel_hdr}")
                    endforeach()
                endif()
            endif()
        endforeach()
    endif()

    set(_transformed_list "")
    set(_seen_src_abs "")
    set(_seen_out_paths "")
    set(_batch_root_srcs "")
    set(_has_deferred_gen FALSE)

    foreach(src IN LISTS TRANSFORM_SOURCES)
        get_filename_component(src_abs "${src}" ABSOLUTE)
        get_source_file_property(_src_is_generated "${src_abs}" GENERATED)
        if(NOT _src_is_generated)
            get_source_file_property(_src_is_generated "${src}" GENERATED)
        endif()
        if(EXISTS "${src_abs}")
            get_filename_component(src_abs "${src_abs}" REALPATH)
        elseif(NOT _src_is_generated)
            continue()
        else()
            set(_has_deferred_gen TRUE)
            get_filename_component(_gen_dir "${src_abs}" DIRECTORY)
            get_filename_component(_gen_name "${src_abs}" NAME)
            if(EXISTS "${_gen_dir}")
                get_filename_component(_gen_dir_real "${_gen_dir}" REALPATH)
                set(src_abs "${_gen_dir_real}/${_gen_name}")
            endif()
        endif()
        if(src_abs IN_LIST _seen_src_abs)
            continue()
        endif()
        list(APPEND _seen_src_abs "${src_abs}")

        get_filename_component(src_name "${src_abs}" NAME)
        get_filename_component(src_dir "${src_abs}" DIRECTORY)
        get_filename_component(parent_name "${src_dir}" NAME)

        set(_use_root_mode FALSE)
        if(NOT "${_root_dir}" STREQUAL "")
            string(FIND "${src_abs}" "${_root_dir}/" _rel_pos)
            if(_rel_pos EQUAL 0)
                file(RELATIVE_PATH _rel_src "${_root_dir}" "${src_abs}")
                set(out_src "${TRANSFORM_OUTPUT_DIR}/${_rel_src}")
                get_filename_component(_out_dir "${out_src}" DIRECTORY)
                file(MAKE_DIRECTORY "${_out_dir}")
                set(_use_root_mode TRUE)
            endif()
        endif()

        if(NOT _use_root_mode)
            set(out_src "${TRANSFORM_OUTPUT_DIR}/${src_name}")
            if(out_src IN_LIST _seen_out_paths)
                set(out_src "${TRANSFORM_OUTPUT_DIR}/${parent_name}_${src_name}")
            endif()
            set(_coll_idx 2)
            while(out_src IN_LIST _seen_out_paths)
                get_filename_component(_stem "${src_name}" NAME_WE)
                get_filename_component(_ext "${src_name}" EXT)
                set(out_src "${TRANSFORM_OUTPUT_DIR}/${parent_name}_${_stem}_${_coll_idx}${_ext}")
                math(EXPR _coll_idx "${_coll_idx} + 1")
            endwhile()
        endif()
        list(APPEND _seen_out_paths "${out_src}")

        if(_use_root_mode)
            if(EXISTS "${src_abs}")
                list(APPEND _batch_root_srcs "${src_abs}")
            endif()
            add_custom_command(
                OUTPUT "${out_src}"
                COMMAND "${_cdd_bin}" ${_common_args}
                    --transform-local-includes
                    --root-dir "${_root_dir}"
                    --out-dir "${TRANSFORM_OUTPUT_DIR}"
                    "${src_abs}"
                DEPENDS "${src_abs}" "${_cdd_bin}"
                COMMENT "Transforming ${src_name} via cdd-c-transform"
                VERBATIM
            )
        else()
            if(EXISTS "${src_abs}")
                execute_process(
                    COMMAND "${_cdd_bin}" ${_common_args} "${src_abs}" -o "${out_src}"
                    RESULT_VARIABLE _res
                )
                if(NOT _res EQUAL 0)
                    message(FATAL_ERROR "auto_win_msvc_transform_sources failed (${_res}) for ${src_abs}")
                endif()
            endif()
            add_custom_command(
                OUTPUT "${out_src}"
                COMMAND "${_cdd_bin}" ${_common_args} "${src_abs}" -o "${out_src}"
                DEPENDS "${src_abs}" "${_cdd_bin}"
                COMMENT "Transforming ${src_name} via cdd-c-transform"
                VERBATIM
            )
        endif()

        list(APPEND _transformed_list "${out_src}")
    endforeach()

    if(_batch_root_srcs)
        execute_process(
            COMMAND "${_cdd_bin}" ${_common_args}
                --transform-local-includes
                --root-dir "${_root_dir}"
                --out-dir "${TRANSFORM_OUTPUT_DIR}"
                ${_batch_root_srcs}
            RESULT_VARIABLE _batch_res
        )
        if(NOT _batch_res EQUAL 0)
            message(FATAL_ERROR "auto_win_msvc_transform_sources batch failed (${_batch_res}) under ${_root_dir}")
        endif()
    endif()

    set(_needs_cdd_int128 ${_has_deferred_gen})
    if(NOT _needs_cdd_int128)
        foreach(_gen_file IN LISTS _transformed_list _transformed_hdr_outputs)
            if(EXISTS "${_gen_file}")
                file(STRINGS "${_gen_file}" _int128_matches REGEX "cdd_int128\\.h" LIMIT_COUNT 1)
                if(_int128_matches)
                    set(_needs_cdd_int128 TRUE)
                    break()
                endif()
            endif()
        endforeach()
    endif()
    if(_needs_cdd_int128)
        _auto_win_msvc_stage_cdd_int128("${TRANSFORM_OUTPUT_DIR}" "${_cdd_bin}")
        include_directories("${TRANSFORM_OUTPUT_DIR}")
    endif()

    set(${TRANSFORM_OUTPUT_VAR} "${_transformed_list}" PARENT_SCOPE)
endfunction()
