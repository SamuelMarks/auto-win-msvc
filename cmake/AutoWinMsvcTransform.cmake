#[=======================================================================[.rst:
AutoWinMsvcTransform
--------------------

Automated out-of-tree Concrete Syntax Tree (CST) C source and template
transformation module powered by host-built ``cdd-c-transform``
(``https://github.com/SamuelMarks/cdd-c``, ``GIT_TAG master``).

Lowers C99, C11, C23, GNU, BSD, Autoconf ``config_h.in``, Gnulib ``.in.h``,
and Glibc ``.gl.h`` constructs into strict MSVC-, OpenWatcom-, Clang-, and
GCC-compatible C out-of-tree at configure and build time without mutating
upstream source checkouts, applying ``.patch``/``.diff`` files, or running
CMake ``string(REPLACE)`` / ``string(REGEX REPLACE)`` rewrites.

Public Commands
^^^^^^^^^^^^^^^

.. command:: auto_win_msvc_transform_sources

  Transforms C translation units (and optionally reachable project headers)
  out-of-tree via ``cdd-c-transform``::

    auto_win_msvc_transform_sources(
        SOURCES <src1.c> [<src2.c> ...]
        [OUTPUT_DIR <dir>]
        [OUTPUT_VAR <var>]
        [SOURCE_ROOT <dir> | ROOT_DIR <dir>]
        [INCLUDE_DIRS <inc1> ...]
        [TRANSFORM_HEADERS]
        [RENAME_MAIN <new_main_fn>]
        [NORMALIZE_MAIN]
        [MULTICALL_PREFIX <prefix>]
        [MULTICALL_RENAME_STATICS]
        [REWRITE_ESCAPED_INCLUDES]
        [BSD_COMPAT]
        [LLP64_SAFE]
        [NO_GLOBAL_INCLUDE_DIRS]
        [DLL_EXPORT_MACRO <macro>]
        [DLL_EXPORTS_GUARD <guard_macro>]
        [DLL_STATIC_GUARD <static_macro>]
        [DLL_DATA_SYMBOLS <sym1> [<sym2> ...]]
        [TARGET_PROFILE <modern|legacy|watcom|iso-c11|iso-c99|iso-c89>]
        [MSVC_VER <1200..1999>]
        [VLA_MODE <alloca|malloc|hybrid>]
        [SAFE_CRT <off|guarded|msvc-only>]
        [EMIT_RESET_FN <fn_name>]
        [EMIT_TU_RESET]
        [EMIT_TU_RESET_PREFIX <prefix>]
        [RESET_HELPER_CALLS <tu_stem:helper_fn> ...]
        [NULL_GUARD_FNS <cleanup_fn> ...]
        [TRACK_LIFECYCLES <init_fn:free_fn:arg_ident> ...]
        [HOOK_CALLS <orig_fn=hook_fn> ...]
        [TARGET_NAME <custom_target>]
        [EXTRA_ARGS <arg1> ...]
    )

.. command:: auto_win_msvc_transform_applet_script_mode

  Transforms one or more applet C translation units in either CMake configure
  mode or ``cmake -P`` script mode, normalizing ``main`` signatures and
  isolating external/static symbols for multicall binaries::

    auto_win_msvc_transform_applet_script_mode(
        [INPUT <in.c> OUTPUT <out.c>]
        [SOURCES <src1.c> ... OUT_DIR <dir> [ROOT_DIR <dir>]]
        [APPLET_ID <applet_ident>]
        [RENAME_MAIN <fn_name>]
        [NORMALIZE_MAIN]
        [MULTICALL_PREFIX <prefix>]
        [MULTICALL_RENAME_STATICS]
        [TRANSFORM_LOCAL_INCLUDES]
        [REWRITE_ESCAPED_INCLUDES]
        [WITH_AUTO_WIN_MSVC]
        [TARGET_PROFILE <profile>]
        [CDD_EXECUTABLE <path>]
        [INCLUDE_DIRS <inc1> ...]
        [EXTRA_ARGS <arg1> ...]
    )

.. command:: auto_win_msvc_generate_autoconf_header

  Instantiates an Autoconf ``config_h.in`` template into ``config.h`` via
  ``cdd-c-transform --autoconf-config-h`` (``CDD_PASS_GNULIB``)::

    auto_win_msvc_generate_autoconf_header(
        TEMPLATE <config_h.in> | INPUT <config_h.in>
        OUTPUT <config.h>
        [CONFIG_GUARD <macro> | GUARD_NAME <macro>]
        [EXTRACT_AC_INIT <configure.ac>]
        [TARBALL_VERSION <.tarball-version>]
        [DEFINES <KEY[=VAL]> ...]
        [UNDEFS <KEY> ...]
        [PREPEND_INCLUDES <hdr> ...]
        [APPEND_INCLUDES <hdr> ...]
        [INCLUDE_DIRS <inc1> ...]
        [WITH_AUTO_WIN_MSVC]
        [TARGET_PROFILE <profile>]
        [CDD_EXECUTABLE <path>]
        [EXTRA_ARGS <arg1> ...]
    )

.. command:: auto_win_msvc_instantiate_gnulib_headers

  Instantiates Gnulib ``.in.h`` and Glibc ``.gl.h`` header templates via
  ``cdd-c-transform`` ``CDD_PASS_GNULIB``::

    auto_win_msvc_instantiate_gnulib_headers(
        [TEMPLATE <foo.in.h> | INPUT <foo.in.h>]
        [OUTPUT <foo.h>]
        [TEMPLATES <in1[:out1]> ...]
        [OUT_DIR <dir>]
        [ROOT_DIR <dir>]
        [SNIPPET_DIR <dir> | GNULIB_SNIPPET_DIR <dir>]
        [SUBSTS <VAR=VAL> ...]
        [SUBST_FILE <file>]
        [GNULIB_DEFAULT_ZERO]
        [GLIBC_TO_GNULIB]
        [DEFINES <KEY[=VAL]> ...]
        [UNDEFS <KEY> ...]
        [PREPEND_INCLUDES <hdr> ...]
        [APPEND_INCLUDES <hdr> ...]
        [INCLUDE_DIRS <inc1> ...]
        [WITH_AUTO_WIN_MSVC]
        [TARGET_PROFILE <profile>]
        [CDD_EXECUTABLE <path>]
        [EXTRA_ARGS <arg1> ...]
    )

Internal Helpers
^^^^^^^^^^^^^^^^

.. command:: _auto_win_msvc_try_cdd_c_transform

  Probes whether a candidate ``cdd-c-transform`` executable exists and exits 0
  on ``--help``.

.. command:: _auto_win_msvc_find_local_cdd_c_source

  Locates an explicitly configured or pre-fetched ``cdd-c`` source checkout.

.. command:: _auto_win_msvc_is_bootstrapped_cdd_stale

  Checks whether a candidate ``cdd-c-transform`` binary is older than the
  resolved local ``cdd-c`` source tree.

.. command:: _auto_win_msvc_resolve_cdd_c_transform

  Resolves or host-bootstraps ``cdd-c-transform`` (fetching ``SamuelMarks/cdd-c``
  at ``GIT_TAG master`` via ``FetchContent_MakeAvailable`` when no explicit
  checkout is configured).

.. command:: _auto_win_msvc_cdd_supports_flag

  Probes ``cdd-c-transform transform --help`` for support of a CLI option or
  target profile token.

.. command:: _auto_win_msvc_select_target_flag

  Computes the ``--target-msvc=<profile>`` flag for the active target toolchain
  (defaulting C11-capable non-MSVC GCC/Clang hosts to ``--target-msvc=iso-c11``
  when supported by the active ``cdd-c-transform`` binary, falling back to
  ``--target-msvc=iso-c99``).

.. command:: _auto_win_msvc_select_default_passes

  Selects the default ``--passes=<list>`` flag for non-Windows POSIX/Emscripten
  C99/C11 hosts (``--passes=c_lowering``) when the caller has not requested an
  explicit ``--passes`` list or Windows DLL export rewriting, avoiding Win32/MSVC
  porting passes on native POSIX toolchains.

.. command:: _auto_win_msvc_write_fallback_cdd_int128

  Writes a self-contained C89 ``cdd_int128.h`` companion header when staging
  128-bit integer support without a local ``cdd-c/include`` tree.

.. command:: _auto_win_msvc_stage_cdd_int128

  Stages ``cdd_int128.h`` and its companion headers into an output directory
  whenever transformed sources reference ``cdd_int128.h``.

.. command:: _auto_win_msvc_prepare_caller_vfork_bridge

  Stages a strict-C89 ``busybox.h`` caller-vfork bridge normalizer and returns
  ``--prepend-include="busybox.h"`` when the consumer already supplies an
  out-of-tree ``_DASH_WINE_FORKSHELL_BRIDGE`` configuration header, preventing
  duplicate ``cdd_vfork_lowering_apply`` instrumentation and routing both Wine
  and native Windows onto caller-frame ``awm_vfork`` subshells.
#]=======================================================================]

if(NOT CMAKE_SCRIPT_MODE_FILE)
    set(_AWM_TRANSFORM_MODULE_DIR "${CMAKE_CURRENT_LIST_DIR}" CACHE INTERNAL "Directory containing AutoWinMsvcTransform.cmake" FORCE)
else()
    set(_AWM_TRANSFORM_MODULE_DIR "${CMAKE_CURRENT_LIST_DIR}")
endif()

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
    if(DEFINED FETCHCONTENT_SOURCE_DIR_CDD_C AND NOT "${FETCHCONTENT_SOURCE_DIR_CDD_C}" STREQUAL "")
        list(APPEND _src_candidates "${FETCHCONTENT_SOURCE_DIR_CDD_C}")
    endif()
    if(DEFINED FETCHCONTENT_SOURCE_DIR_CDD-C AND NOT "${FETCHCONTENT_SOURCE_DIR_CDD-C}" STREQUAL "")
        list(APPEND _src_candidates "${FETCHCONTENT_SOURCE_DIR_CDD-C}")
    endif()
    if(DEFINED FETCHCONTENT_SOURCE_DIR_AWM_HOST_CDD_C AND NOT "${FETCHCONTENT_SOURCE_DIR_AWM_HOST_CDD_C}" STREQUAL "")
        list(APPEND _src_candidates "${FETCHCONTENT_SOURCE_DIR_AWM_HOST_CDD_C}")
    endif()
    list(APPEND _src_candidates
        "${_awm_root}/../cdd-c"
        "${_awm_root}/../cdd-openapi-test-harness/cdd-c"
    )
    if(DEFINED CMAKE_SOURCE_DIR AND NOT "${CMAKE_SOURCE_DIR}" STREQUAL "")
        list(APPEND _src_candidates
            "${CMAKE_SOURCE_DIR}/../cdd-c"
            "${CMAKE_SOURCE_DIR}/../cdd-openapi-test-harness/cdd-c"
        )
    endif()
    if(DEFINED CMAKE_BINARY_DIR AND NOT "${CMAKE_BINARY_DIR}" STREQUAL "")
        list(APPEND _src_candidates
            "${CMAKE_BINARY_DIR}/_awm_host_cdd_c/src"
        )
    endif()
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
    file(GLOB_RECURSE _cdd_inputs
        "${_cdd_src}/src/*"
        "${_cdd_src}/include/*"
        "${_cdd_src}/cmake/*"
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

function(_auto_win_msvc_resolve_cdd_c_transform_uncached _out_exe)
    _auto_win_msvc_find_local_cdd_c_source(_cdd_src)
    set(_force_rebuild_host_cdd FALSE)

    if("${CMAKE_BINARY_DIR}" STREQUAL "")
        set(_eff_bin_dir "${CMAKE_CURRENT_BINARY_DIR}")
    else()
        set(_eff_bin_dir "${CMAKE_BINARY_DIR}")
    endif()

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
                if(NOT CMAKE_SCRIPT_MODE_FILE)
                    set(CDD_C_TRANSFORM_EXECUTABLE "$ENV{CDD_C_TRANSFORM_EXECUTABLE}" CACHE FILEPATH "Host cdd-c-transform executable" FORCE)
                endif()
                set(${_out_exe} "$ENV{CDD_C_TRANSFORM_EXECUTABLE}" PARENT_SCOPE)
                return()
            endif()
        endif()
    endif()

    foreach(_host_cached
        "${_eff_bin_dir}/_awm_host_cdd_c/build/cdd-c-transform"
        "${_eff_bin_dir}/_awm_host_cdd_c/build/cdd-c-transform.exe"
        "${_eff_bin_dir}/_awm_host_cdd_c/build/Release/cdd-c-transform.exe"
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
            "${_eff_bin_dir}/_awm_host_cdd_c/build/cdd-c-transform"
            "${_eff_bin_dir}/_awm_host_cdd_c/build/cdd-c-transform.exe"
            "${_eff_bin_dir}/_awm_host_cdd_c/build/Release/cdd-c-transform.exe"
        )
        if(NOT "${_cdd_src}" STREQUAL "")
            list(APPEND _candidates
                "${_cdd_src}/build_clang/cdd-c-transform"
                "${_cdd_src}/build_clang/cdd-c-transform.exe"
                "${_cdd_src}/build_gcc/cdd-c-transform"
                "${_cdd_src}/build_gcc/cdd-c-transform.exe"
                "${_cdd_src}/build/cdd-c-transform"
                "${_cdd_src}/build/cdd-c-transform.exe"
                "${_cdd_src}/build/Release/cdd-c-transform.exe"
                "${_cdd_src}/build_host/cdd-c-transform"
                "${_cdd_src}/build_host/cdd-c-transform.exe"
            )
        endif()
        find_program(_path_cdd NAMES cdd-c-transform NO_CACHE)
        if(_path_cdd)
            list(APPEND _candidates "${_path_cdd}")
        endif()

        foreach(_cand IN LISTS _candidates)
            get_filename_component(_cand_abs "${_cand}" ABSOLUTE)
            _auto_win_msvc_is_bootstrapped_cdd_stale("${_cand_abs}" "${_cdd_src}" _cand_stale)
            if(NOT _cand_stale)
                _auto_win_msvc_try_cdd_c_transform("${_cand_abs}" _cand_ok)
                if(_cand_ok)
                    if(NOT CMAKE_SCRIPT_MODE_FILE)
                        set(CDD_C_TRANSFORM_EXECUTABLE "${_cand_abs}" CACHE FILEPATH "Host cdd-c-transform executable" FORCE)
                    endif()
                    set(${_out_exe} "${_cand_abs}" PARENT_SCOPE)
                    return()
                endif()
            endif()
        endforeach()
    endif()

    file(MAKE_DIRECTORY "${_eff_bin_dir}/_awm_host_cdd_c")
    file(LOCK "${_eff_bin_dir}/_awm_host_cdd_c/bootstrap.lock" GUARD FUNCTION RESULT_VARIABLE _awm_lock_rc TIMEOUT 600)
    if(NOT _force_rebuild_host_cdd)
        foreach(_locked_cand
            "${_eff_bin_dir}/_awm_host_cdd_c/build/cdd-c-transform"
            "${_eff_bin_dir}/_awm_host_cdd_c/build/cdd-c-transform.exe"
            "${_eff_bin_dir}/_awm_host_cdd_c/build/Release/cdd-c-transform.exe"
            "${_eff_bin_dir}/_awm_host_cdd_c/master_build/cdd-c-transform"
            "${_eff_bin_dir}/_awm_host_cdd_c/master_build/cdd-c-transform.exe"
            "${_eff_bin_dir}/_awm_host_cdd_c/master_build/Release/cdd-c-transform.exe"
        )
            _auto_win_msvc_try_cdd_c_transform("${_locked_cand}" _locked_ok)
            if(_locked_ok)
                if(NOT CMAKE_SCRIPT_MODE_FILE)
                    set(CDD_C_TRANSFORM_EXECUTABLE "${_locked_cand}" CACHE FILEPATH "Host cdd-c-transform executable" FORCE)
                endif()
                set(ENV{CDD_C_TRANSFORM_EXECUTABLE} "${_locked_cand}")
                set(${_out_exe} "${_locked_cand}" PARENT_SCOPE)
                return()
            endif()
        endforeach()
    endif()

    set(_cdd_fetched_master FALSE)
    if("${_cdd_src}" STREQUAL "")
        set(_cdd_src "${_eff_bin_dir}/_awm_host_cdd_c/src")
        if(NOT CMAKE_SCRIPT_MODE_FILE)
            include(FetchContent)
            FetchContent_Declare(
                awm_host_cdd_c
                GIT_REPOSITORY "https://github.com/SamuelMarks/cdd-c.git"
                GIT_TAG "master"
                SOURCE_DIR "${_cdd_src}"
                SOURCE_SUBDIR "__awm_host_bootstrap_only__"
            )
            FetchContent_MakeAvailable(awm_host_cdd_c)
        else()
            if(NOT EXISTS "${_cdd_src}/CMakeLists.txt")
                find_package(Git REQUIRED)
                if(EXISTS "${_cdd_src}")
                    file(REMOVE_RECURSE "${_cdd_src}")
                endif()
                execute_process(
                    COMMAND "${GIT_EXECUTABLE}" clone --depth 1 --branch master "https://github.com/SamuelMarks/cdd-c.git" "${_cdd_src}"
                    RESULT_VARIABLE _clone_rc
                )
                if(NOT _clone_rc EQUAL 0)
                    message(FATAL_ERROR "Failed to clone cdd-c for host cdd-c-transform bootstrap (${_clone_rc})")
                endif()
            endif()
        endif()
        set(_cdd_fetched_master TRUE)
    endif()

    set(_host_wrap_dir "${_eff_bin_dir}/_awm_host_cdd_c/host_wrapper")
    file(MAKE_DIRECTORY "${_host_wrap_dir}")
    file(WRITE "${_host_wrap_dir}/CMakeLists.txt"
"cmake_minimum_required(VERSION 3.18...4.0)\n"
"project(awm_host_cdd_bootstrap LANGUAGES C)\n"
"set(CMAKE_RUNTIME_OUTPUT_DIRECTORY \"\${CMAKE_BINARY_DIR}\")\n"
"add_compile_definitions(\n"
"    _CRT_SECURE_NO_WARNINGS\n"
"    _CRT_NONSTDC_NO_DEPRECATE\n"
"    _CRT_NONSTDC_NO_WARNINGS\n"
")\n"
"add_subdirectory(\"\${AWM_CDD_C_SOURCE_DIR}\" \"\${CMAKE_BINARY_DIR}/cdd_c\")\n"
    )

    set(_host_bld "${_eff_bin_dir}/_awm_host_cdd_c/build")
    if(EXISTS "${_host_bld}/CMakeCache.txt")
        file(STRINGS "${_host_bld}/CMakeCache.txt" _host_home_lines REGEX "^CMAKE_HOME_DIRECTORY:INTERNAL=")
        get_filename_component(_wrap_real "${_host_wrap_dir}" REALPATH)
        set(_cache_matches_wrap FALSE)
        string(LENGTH "CMAKE_HOME_DIRECTORY:INTERNAL=" _home_prefix_len)
        foreach(_hl IN LISTS _host_home_lines)
            string(SUBSTRING "${_hl}" ${_home_prefix_len} -1 _hl_dir)
            if(EXISTS "${_hl_dir}")
                get_filename_component(_hl_real "${_hl_dir}" REALPATH)
                if("${_hl_real}" STREQUAL "${_wrap_real}")
                    set(_cache_matches_wrap TRUE)
                endif()
            endif()
        endforeach()
        if(NOT _cache_matches_wrap)
            file(REMOVE "${_host_bld}/CMakeCache.txt")
            file(REMOVE_RECURSE "${_host_bld}/CMakeFiles")
        endif()
    endif()
    file(MAKE_DIRECTORY "${_host_bld}")
    set(_host_cmake_extra_args "")
    if(CYGWIN)
        list(APPEND _host_cmake_extra_args -G "Unix Makefiles")
        if(EXISTS "/usr/bin/make")
            list(APPEND _host_cmake_extra_args "-DCMAKE_MAKE_PROGRAM=/usr/bin/make")
        elseif(EXISTS "/bin/make")
            list(APPEND _host_cmake_extra_args "-DCMAKE_MAKE_PROGRAM=/bin/make")
        elseif(CMAKE_MAKE_PROGRAM)
            list(APPEND _host_cmake_extra_args "-DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}")
        endif()
        if(EXISTS "/usr/bin/gcc")
            list(APPEND _host_cmake_extra_args "-DCMAKE_C_COMPILER=/usr/bin/gcc")
        endif()
    elseif(MINGW AND NOT CMAKE_CROSSCOMPILING)
        if(CMAKE_GENERATOR)
            list(APPEND _host_cmake_extra_args -G "${CMAKE_GENERATOR}")
        endif()
        if(CMAKE_MAKE_PROGRAM AND EXISTS "${CMAKE_MAKE_PROGRAM}")
            list(APPEND _host_cmake_extra_args "-DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}")
        endif()
        if(CMAKE_C_COMPILER AND EXISTS "${CMAKE_C_COMPILER}")
            list(APPEND _host_cmake_extra_args "-DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}")
        endif()
    endif()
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
            -S "${_host_wrap_dir}"
            -B "${_host_bld}"
            ${_host_cmake_extra_args}
            "-DAWM_CDD_C_SOURCE_DIR=${_cdd_src}"
            -DCMAKE_BUILD_TYPE=Release
            -DCDD_C_TRANSFORMER_ONLY=ON
            -DBUILD_TESTING=OFF
            -DC_CDD_BUILD_TESTS=OFF
            -DC_CDD_INSTALL=OFF
        RESULT_VARIABLE _cfg_rc
    )
    if(_cfg_rc EQUAL 0)
        execute_process(
            COMMAND "${CMAKE_COMMAND}" --build "${_host_bld}" --target cdd-c-transform --config Release --parallel
            RESULT_VARIABLE _bld_rc
        )
    else()
        set(_bld_rc "${_cfg_rc}")
    endif()
    if(NOT _bld_rc EQUAL 0)
        set(_fallback_src "${_eff_bin_dir}/_awm_host_cdd_c/master_src")
        if(NOT _cdd_fetched_master AND NOT "${_cdd_src}" STREQUAL "${_fallback_src}")
            message(STATUS "[auto-win-msvc] Local cdd-c tree ${_cdd_src} failed to build (${_bld_rc}); falling back to SamuelMarks/cdd-c@master")
            if(NOT CMAKE_SCRIPT_MODE_FILE)
                include(FetchContent)
                FetchContent_Declare(
                    awm_host_cdd_c_master
                    GIT_REPOSITORY "https://github.com/SamuelMarks/cdd-c.git"
                    GIT_TAG "master"
                    SOURCE_DIR "${_fallback_src}"
                    SOURCE_SUBDIR "__awm_host_bootstrap_only__"
                )
                FetchContent_MakeAvailable(awm_host_cdd_c_master)
            else()
                find_package(Git REQUIRED)
                file(REMOVE_RECURSE "${_fallback_src}")
                execute_process(
                    COMMAND "${GIT_EXECUTABLE}" clone --depth 1 --branch master "https://github.com/SamuelMarks/cdd-c.git" "${_fallback_src}"
                    RESULT_VARIABLE _fb_clone_rc
                )
                if(NOT _fb_clone_rc EQUAL 0)
                    message(FATAL_ERROR "Failed to clone fallback cdd-c@master (${_fb_clone_rc})")
                endif()
            endif()
            set(_host_bld "${_eff_bin_dir}/_awm_host_cdd_c/master_build")
            file(MAKE_DIRECTORY "${_host_bld}")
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
                    -S "${_host_wrap_dir}"
                    -B "${_host_bld}"
                    ${_host_cmake_extra_args}
                    "-DAWM_CDD_C_SOURCE_DIR=${_fallback_src}"
                    -DCMAKE_BUILD_TYPE=Release
                    -DCDD_C_TRANSFORMER_ONLY=ON
                    -DBUILD_TESTING=OFF
                    -DC_CDD_BUILD_TESTS=OFF
                    -DC_CDD_INSTALL=OFF
                RESULT_VARIABLE _cfg_rc
            )
            if(NOT _cfg_rc EQUAL 0)
                message(FATAL_ERROR "Fallback host cdd-c-transform CMake configure failed (${_cfg_rc})")
            endif()
            execute_process(
                COMMAND "${CMAKE_COMMAND}" --build "${_host_bld}" --target cdd-c-transform --config Release --parallel
                RESULT_VARIABLE _bld_rc
            )
        endif()
        if(NOT _bld_rc EQUAL 0)
            message(FATAL_ERROR "Host cdd-c-transform CMake build failed (${_bld_rc})")
        endif()
    endif()

    foreach(_built_cand
        "${_host_bld}/cdd-c-transform"
        "${_host_bld}/cdd-c-transform.exe"
        "${_host_bld}/Release/cdd-c-transform.exe"
    )
        _auto_win_msvc_try_cdd_c_transform("${_built_cand}" _built_ok)
        if(_built_ok)
            if(NOT CMAKE_SCRIPT_MODE_FILE)
                set(CDD_C_TRANSFORM_EXECUTABLE "${_built_cand}" CACHE FILEPATH "Host cdd-c-transform executable" FORCE)
            endif()
            set(${_out_exe} "${_built_cand}" PARENT_SCOPE)
            return()
        endif()
    endforeach()

    message(FATAL_ERROR "Bootstrapped cdd-c-transform binary not runnable in ${_host_bld}")
endfunction()

function(_auto_win_msvc_resolve_cdd_c_transform _out_exe)
    if(NOT CMAKE_SCRIPT_MODE_FILE)
        get_property(_memo_cdd GLOBAL PROPERTY _AWM_RESOLVED_CDD_BIN)
        if(NOT "${_memo_cdd}" STREQUAL "" AND EXISTS "${_memo_cdd}")
            if(NOT DEFINED CDD_C_TRANSFORM_EXECUTABLE OR "${CDD_C_TRANSFORM_EXECUTABLE}" STREQUAL "" OR "${CDD_C_TRANSFORM_EXECUTABLE}" STREQUAL "${_memo_cdd}")
                set(ENV{CDD_C_TRANSFORM_EXECUTABLE} "${_memo_cdd}")
                set(${_out_exe} "${_memo_cdd}" PARENT_SCOPE)
                return()
            endif()
        endif()
    endif()
    _auto_win_msvc_resolve_cdd_c_transform_uncached(_resolved_cdd)
    if(NOT "${_resolved_cdd}" STREQUAL "")
        set(ENV{CDD_C_TRANSFORM_EXECUTABLE} "${_resolved_cdd}")
        if(NOT CMAKE_SCRIPT_MODE_FILE)
            set_property(GLOBAL PROPERTY _AWM_RESOLVED_CDD_BIN "${_resolved_cdd}")
        endif()
    endif()
    set(${_out_exe} "${_resolved_cdd}" PARENT_SCOPE)
endfunction()

function(_auto_win_msvc_cdd_supports_flag _cdd_bin _needle _out_supported)
    set(${_out_supported} FALSE PARENT_SCOPE)
    if("${_cdd_bin}" STREQUAL "" OR NOT EXISTS "${_cdd_bin}")
        return()
    endif()
    set(_have_memo_help FALSE)
    if(NOT CMAKE_SCRIPT_MODE_FILE)
        get_property(_memo_bin GLOBAL PROPERTY _AWM_CDD_HELP_BIN)
        if("${_memo_bin}" STREQUAL "${_cdd_bin}")
            get_property(_help_combined GLOBAL PROPERTY _AWM_CDD_HELP_TEXT)
            set(_have_memo_help TRUE)
        endif()
    endif()
    if(NOT _have_memo_help)
        execute_process(
            COMMAND "${_cdd_bin}" transform --help
            OUTPUT_VARIABLE _help_out
            ERROR_VARIABLE _help_err
            RESULT_VARIABLE _help_rc
        )
        if(NOT _help_rc EQUAL 0)
            return()
        endif()
        set(_help_combined "${_help_out}${_help_err}")
        if(NOT CMAKE_SCRIPT_MODE_FILE)
            set_property(GLOBAL PROPERTY _AWM_CDD_HELP_BIN "${_cdd_bin}")
            set_property(GLOBAL PROPERTY _AWM_CDD_HELP_TEXT "${_help_combined}")
        endif()
    endif()
    string(FIND "${_help_combined}" "${_needle}" _found_pos)
    if(NOT _found_pos EQUAL -1)
        set(${_out_supported} TRUE PARENT_SCOPE)
    endif()
endfunction()

function(_auto_win_msvc_select_target_flag _explicit_profile _cdd_bin _out_flag)
    if(NOT "${_explicit_profile}" STREQUAL "")
        set(${_out_flag} "--target-msvc=${_explicit_profile}" PARENT_SCOPE)
        return()
    endif()
    if(CMAKE_SYSTEM_NAME STREQUAL "DOS" OR CMAKE_C_COMPILER_ID MATCHES "Watcom")
        set(${_out_flag} "--target-msvc=watcom" PARENT_SCOPE)
    elseif(MSVC AND MSVC_VERSION LESS 1928)
        set(${_out_flag} "--target-msvc=legacy" PARENT_SCOPE)
    elseif(MSVC)
        set(${_out_flag} "--target-msvc=modern" PARENT_SCOPE)
    elseif(NOT CMAKE_SCRIPT_MODE_FILE AND (NOT DEFINED CMAKE_C11_COMPILE_FEATURES OR "${CMAKE_C11_COMPILE_FEATURES}" STREQUAL ""))
        set(${_out_flag} "--target-msvc=iso-c99" PARENT_SCOPE)
    else()
        _auto_win_msvc_cdd_supports_flag("${_cdd_bin}" "iso-c11" _supports_iso_c11)
        if(_supports_iso_c11)
            set(${_out_flag} "--target-msvc=iso-c11" PARENT_SCOPE)
        else()
            set(${_out_flag} "--target-msvc=iso-c99" PARENT_SCOPE)
        endif()
    endif()
endfunction()

function(_auto_win_msvc_select_default_passes _target_flag _has_dll_opts _extra_args _out_passes_flag)
    set(${_out_passes_flag} "" PARENT_SCOPE)
    foreach(_arg IN LISTS _extra_args)
        string(FIND "${_arg}" "--passes" _passes_pos)
        if(_passes_pos EQUAL 0 OR "${_arg}" STREQUAL "--bsd-compat")
            return()
        endif()
    endforeach()
    if(_has_dll_opts OR CMAKE_SCRIPT_MODE_FILE)
        return()
    endif()
    if(NOT WIN32 AND NOT MSVC AND NOT CMAKE_SYSTEM_NAME STREQUAL "DOS" AND NOT CMAKE_C_COMPILER_ID MATCHES "Watcom")
        if("${_target_flag}" STREQUAL "--target-msvc=iso-c11" OR "${_target_flag}" STREQUAL "--target-msvc=iso-c99")
            set(${_out_passes_flag} "--passes=c_lowering" PARENT_SCOPE)
        endif()
    endif()
endfunction()

function(_auto_win_msvc_write_fallback_cdd_int128 _dest_hdr)
    file(WRITE "${_dest_hdr}"
"/* cdd_int128.h - Self-contained C89 128-bit integer fallback companion */\n"
"#ifndef CDD_INT128_H\n"
"#define CDD_INT128_H\n"
"\n"
"/* clang-format off */\n"
"#include <stddef.h>\n"
"#if defined(_MSC_VER) && _MSC_VER < 1600\n"
"typedef __int32 int32_t;\n"
"typedef unsigned __int32 uint32_t;\n"
"typedef __int64 int64_t;\n"
"typedef unsigned __int64 uint64_t;\n"
"#else\n"
"#include <stdint.h>\n"
"#endif\n"
"/* clang-format on */\n"
"\n"
"#ifdef __cplusplus\n"
"extern \"C\" {\n"
"#endif /* __cplusplus */\n"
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
"typedef enum cdd_c_error {\n"
"  CDD_C_ERROR_FORCE_SIGNED = -1,\n"
"  CDD_C_SUCCESS = 0,\n"
"  CDD_C_ERROR_MEMORY = 1,\n"
"  CDD_C_ERROR_INVALID_ARGUMENT = 2,\n"
"  CDD_C_ERROR_IO = 3,\n"
"  CDD_C_ERROR_SYSTEM = 4,\n"
"  CDD_C_ERROR_NOT_FOUND = 5,\n"
"  CDD_C_ERROR_PARSE = 6,\n"
"  CDD_C_ERROR_UNKNOWN = 7\n"
"} cdd_c_error_t;\n"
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
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_divmod(cdd_uint128_t num, cdd_uint128_t den, cdd_uint128_t *quot, cdd_uint128_t *rem) {\n"
"  cdd_uint128_t q, r; int i; cdd_c_error_t rc = CDD_C_SUCCESS;\n"
"  if (den.high == 0 && den.low == 0) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  q.high = 0; q.low = 0; r.high = 0; r.low = 0;\n"
"  for (i = 127; i >= 0; i--) {\n"
"    int bit = (i < 64) ? (int)((num.low >> i) & 1U) : (int)((num.high >> (i - 64)) & 1U);\n"
"    rc = (cdd_c_error_t)((int)rc | (int)cdd_uint128_shl(r, 1U, &r));\n"
"    r.low |= (uint64_t)bit;\n"
"    if (r.high > den.high || (r.high == den.high && r.low >= den.low)) {\n"
"      rc = (cdd_c_error_t)((int)rc | (int)cdd_uint128_sub(r, den, &r));\n"
"      if (i < 64) q.low |= ((uint64_t)1 << i); else q.high |= ((uint64_t)1 << (i - 64));\n"
"    }\n"
"  }\n"
"  if (quot) *quot = q;\n"
"  if (rem) *rem = r;\n"
"  return rc;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_div(cdd_uint128_t a, cdd_uint128_t b, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  return cdd_uint128_divmod(a, b, out, NULL);\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_uint128_mod(cdd_uint128_t a, cdd_uint128_t b, cdd_uint128_t *out) {\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  return cdd_uint128_divmod(a, b, NULL, out);\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_div(cdd_int128_t a, cdd_int128_t b, cdd_int128_t *out) {\n"
"  cdd_uint128_t ua, ub, uq, z; int sa = (a.high < 0), sb = (b.high < 0); cdd_c_error_t rc;\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  z.high = 0; z.low = 0; ua.high = (uint64_t)a.high; ua.low = a.low; ub.high = (uint64_t)b.high; ub.low = b.low;\n"
"  if (sa) (void)cdd_uint128_sub(z, ua, &ua);\n"
"  if (sb) (void)cdd_uint128_sub(z, ub, &ub);\n"
"  rc = cdd_uint128_divmod(ua, ub, &uq, NULL);\n"
"  if (rc != CDD_C_SUCCESS) return rc;\n"
"  if (sa ^ sb) (void)cdd_uint128_sub(z, uq, &uq);\n"
"  out->high = (int64_t)uq.high; out->low = uq.low; return CDD_C_SUCCESS;\n"
"}\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_int128_mod(cdd_int128_t a, cdd_int128_t b, cdd_int128_t *out) {\n"
"  cdd_uint128_t ua, ub, ur, z; int sa = (a.high < 0), sb = (b.high < 0); cdd_c_error_t rc;\n"
"  if (!out) return CDD_C_ERROR_INVALID_ARGUMENT;\n"
"  z.high = 0; z.low = 0; ua.high = (uint64_t)a.high; ua.low = a.low; ub.high = (uint64_t)b.high; ub.low = b.low;\n"
"  if (sa) (void)cdd_uint128_sub(z, ua, &ua);\n"
"  if (sb) (void)cdd_uint128_sub(z, ub, &ub);\n"
"  rc = cdd_uint128_divmod(ua, ub, NULL, &ur);\n"
"  if (rc != CDD_C_SUCCESS) return rc;\n"
"  if (sa) (void)cdd_uint128_sub(z, ur, &ur);\n"
"  out->high = (int64_t)ur.high; out->low = ur.low; return CDD_C_SUCCESS;\n"
"}\n"
"#if defined(__SIZEOF_INT128__)\n"
"__extension__ typedef __int128 cdd_native_int128_t;\n"
"static CDD_INT128_INLINE cdd_c_error_t cdd_make_int128_from_native(cdd_native_int128_t val, cdd_int128_t *out) {\n"
"  return cdd_make_int128((int64_t)(val >> 64), (uint64_t)val, out);\n"
"}\n"
"#define CDD_VA_ARG_INT128_INTO(ap, is_signed, out_ptr) cdd_make_int128_from_native(va_arg(ap, cdd_native_int128_t), (out_ptr))\n"
"#else\n"
"#define CDD_VA_ARG_INT128_INTO(ap, is_signed, out_ptr) (*(out_ptr) = va_arg(ap, cdd_int128_t), CDD_C_SUCCESS)\n"
"#endif\n"
"#ifdef __cplusplus\n"
"}\n"
"#endif /* __cplusplus */\n"
"#endif /* CDD_INT128_H */\n"
    )
endfunction()

function(_auto_win_msvc_stage_cdd_int128 _out_dir _cdd_bin)
    set(_cdd_inc "")
    get_filename_component(_bin_dir "${_cdd_bin}" DIRECTORY)
    foreach(_rel ".." "../.." "../../..")
        get_filename_component(_cand_root "${_bin_dir}/${_rel}" ABSOLUTE)
        if(EXISTS "${_cand_root}/include/cdd_int128.h")
            set(_cdd_inc "${_cand_root}/include")
            break()
        elseif(EXISTS "${_cand_root}/src/include/cdd_int128.h")
            set(_cdd_inc "${_cand_root}/src/include")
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
            file(WRITE "${_out_dir}/c_cdd_export.h" "/** @file c_cdd_export.h\n * @brief Header-only export stub for staged cdd_int128.h.\n */\n#ifndef C_CDD_EXPORT_H\n#define C_CDD_EXPORT_H\n#ifdef __cplusplus\nextern \"C\" {\n#endif /* __cplusplus */\n#ifndef C_CDD_EXPORT\n#define C_CDD_EXPORT\n#endif\n#ifdef __cplusplus\n}\n#endif /* __cplusplus */\n#endif /* C_CDD_EXPORT_H */\n")
        endif()
        if(EXISTS "${_cdd_inc}/msvc/stdint.h")
            file(MAKE_DIRECTORY "${_out_dir}/msvc")
            file(COPY "${_cdd_inc}/msvc/stdint.h" DESTINATION "${_out_dir}/msvc")
        endif()
    else()
        _auto_win_msvc_write_fallback_cdd_int128("${_out_dir}/cdd_int128.h")
    endif()
endfunction()

function(_auto_win_msvc_prepare_caller_vfork_bridge _inc_dirs _root_dir _out_dir _cdd_bin _no_global_inc _out_flags)
    set(${_out_flags} "" PARENT_SCOPE)
    if(NOT "${_root_dir}" STREQUAL "")
        if(EXISTS "${_root_dir}/include/busybox.h" OR EXISTS "${_root_dir}/include/libbb.h")
            return()
        endif()
    endif()
    _auto_win_msvc_cdd_supports_flag("${_cdd_bin}" "--prepend-include" _supports_prepend)
    if(NOT _supports_prepend)
        return()
    endif()
    set(_has_dash_bridge FALSE)
    foreach(_inc_dir IN LISTS _inc_dirs)
        if(EXISTS "${_inc_dir}/config.h")
            file(STRINGS "${_inc_dir}/config.h" _bridge_hit REGEX "_DASH_WINE_FORKSHELL_BRIDGE" LIMIT_COUNT 1)
            if(_bridge_hit)
                set(_has_dash_bridge TRUE)
                break()
            endif()
        endif()
    endforeach()
    if(NOT _has_dash_bridge)
        return()
    endif()

    file(MAKE_DIRECTORY "${_out_dir}")
    file(WRITE "${_out_dir}/busybox.h"
"/* Generated out-of-tree by AutoWinMsvcTransform.cmake for caller vfork bridges */\n"
"#ifndef AWM_CALLER_VFORK_BRIDGE_GUARD_H\n"
"#define AWM_CALLER_VFORK_BRIDGE_GUARD_H 1\n"
"#if defined(HAVE_CONFIG_H) && !defined(DASH_WINDOWS_GENERATED_CONFIG_H)\n"
"#include \"config.h\"\n"
"#endif\n"
"#if (defined(_WIN32) || defined(_MSC_VER)) && !defined(__DOS__) && !defined(__MSDOS__) && defined(_DASH_WINE_FORKSHELL_BRIDGE)\n"
"#if defined(__GNUC__) || defined(__clang__)\n"
"#define AWM_DASH_BRIDGE_INLINE static __inline__ __attribute__((__unused__))\n"
"#elif defined(_MSC_VER) || defined(__WATCOMC__)\n"
"#define AWM_DASH_BRIDGE_INLINE static __inline\n"
"#else\n"
"#define AWM_DASH_BRIDGE_INLINE static\n"
"#endif\n"
"AWM_DASH_BRIDGE_INLINE int _awm_dash_no_native_fork(void)\n"
"{\n"
"    return 0;\n"
"}\n"
"AWM_DASH_BRIDGE_INLINE void _awm_dash_subshell_exit(int st)\n"
"{\n"
"    int d = awm_vfork_depth();\n"
"    if (d > 0) {\n"
"        struct _dash_wine_subshell_save *s = _dash_wine_save_slot(d - 1);\n"
"        if (s->is_subshell) {\n"
"            if (!s->in_exitshell && trapcnt > s->saved_trapcnt) {\n"
"                s->in_exitshell = 1;\n"
"                exitstatus = st;\n"
"                vforked = 0;\n"
"                exitshell();\n"
"            }\n"
"            unwindredir(NULL);\n"
"            awm_user_flushall();\n"
"        }\n"
"        awm_vfork_exit(st);\n"
"    }\n"
"    posix__exit(st);\n"
"}\n"
"#undef _dash_has_native_fork\n"
"#define _dash_has_native_fork() _awm_dash_no_native_fork()\n"
"#undef _exit\n"
"#define _exit(st) _awm_dash_subshell_exit(st)\n"
"#endif\n"
"#endif /* AWM_CALLER_VFORK_BRIDGE_GUARD_H */\n"
    )
    if(NOT _no_global_inc AND NOT CMAKE_SCRIPT_MODE_FILE)
        include_directories(BEFORE "${_out_dir}")
    endif()
    set(${_out_flags} "--prepend-include=\"busybox.h\"" PARENT_SCOPE)
endfunction()

function(auto_win_msvc_transform_sources)
    cmake_parse_arguments(TRANSFORM
        "TRANSFORM_HEADERS;NORMALIZE_MAIN;MULTICALL_RENAME_STATICS;REWRITE_ESCAPED_INCLUDES;BSD_COMPAT;LLP64_SAFE;EMIT_TU_RESET;NO_GLOBAL_INCLUDE_DIRS"
        "OUTPUT_DIR;OUTPUT_VAR;RENAME_MAIN;SOURCE_ROOT;ROOT_DIR;TARGET_NAME;DLL_EXPORT_MACRO;DLL_EXPORTS_GUARD;DLL_STATIC_GUARD;MULTICALL_PREFIX;TARGET_PROFILE;MSVC_VER;VLA_MODE;SAFE_CRT;EMIT_RESET_FN;EMIT_TU_RESET_PREFIX"
        "SOURCES;INCLUDE_DIRS;EXTRA_ARGS;DLL_DATA_SYMBOLS;RESET_HELPER_CALLS;NULL_GUARD_FNS;TRACK_LIFECYCLES;HOOK_CALLS"
        ${ARGN}
    )

    if(NOT TRANSFORM_OUTPUT_DIR)
        set(TRANSFORM_OUTPUT_DIR "${CMAKE_CURRENT_BINARY_DIR}/src_gen")
    endif()
    if(NOT TRANSFORM_OUTPUT_VAR)
        set(TRANSFORM_OUTPUT_VAR "TRANSFORMED_SOURCES")
    endif()

    _auto_win_msvc_resolve_cdd_c_transform(_cdd_bin)
    _auto_win_msvc_select_target_flag("${TRANSFORM_TARGET_PROFILE}" "${_cdd_bin}" _target_flag)
    _auto_win_msvc_cdd_supports_flag("${_cdd_bin}" "--depfile" _cdd_supports_depfile)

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

    set(_opt_flags "")
    if(MSVC AND NOT CMAKE_SCRIPT_MODE_FILE
       AND "${_target_flag}" STREQUAL "--target-msvc=modern"
       AND DEFINED CMAKE_C_STANDARD
       AND (CMAKE_C_STANDARD EQUAL 90 OR CMAKE_C_STANDARD EQUAL 99))
        set(_has_explicit_cstd FALSE)
        foreach(_ea IN LISTS TRANSFORM_EXTRA_ARGS)
            if("${_ea}" STREQUAL "--target-c89" OR "${_ea}" STREQUAL "--target-c99")
                set(_has_explicit_cstd TRUE)
                break()
            endif()
        endforeach()
        if(NOT _has_explicit_cstd)
            list(APPEND _opt_flags "--target-c99")
        endif()
    endif()
    if(TRANSFORM_RENAME_MAIN)
        list(APPEND _opt_flags "--rename-main" "${TRANSFORM_RENAME_MAIN}")
    endif()
    if(TRANSFORM_NORMALIZE_MAIN)
        list(APPEND _opt_flags "--normalize-main-signature")
    endif()
    if(TRANSFORM_MULTICALL_PREFIX)
        list(APPEND _opt_flags "--multicall-prefix" "${TRANSFORM_MULTICALL_PREFIX}")
    endif()
    if(TRANSFORM_MULTICALL_RENAME_STATICS)
        list(APPEND _opt_flags "--multicall-rename-statics")
    endif()
    if(TRANSFORM_REWRITE_ESCAPED_INCLUDES)
        list(APPEND _opt_flags "--rewrite-escaped-relative-includes")
    endif()
    if(TRANSFORM_DLL_EXPORT_MACRO)
        list(APPEND _opt_flags "--dll-export-macro" "${TRANSFORM_DLL_EXPORT_MACRO}")
    endif()
    if(TRANSFORM_DLL_EXPORTS_GUARD)
        list(APPEND _opt_flags "--dll-exports-guard" "${TRANSFORM_DLL_EXPORTS_GUARD}")
    endif()
    if(TRANSFORM_DLL_STATIC_GUARD)
        list(APPEND _opt_flags "--dll-static-guard" "${TRANSFORM_DLL_STATIC_GUARD}")
    endif()
    foreach(_dll_sym IN LISTS TRANSFORM_DLL_DATA_SYMBOLS)
        string(FIND "${_dll_sym}" "," _comma_pos)
        if(NOT _comma_pos EQUAL -1)
            list(APPEND _opt_flags "--dll-data-symbols" "${_dll_sym}")
        else()
            list(APPEND _opt_flags "--dll-data-symbol" "${_dll_sym}")
        endif()
    endforeach()
    if(TRANSFORM_BSD_COMPAT)
        _auto_win_msvc_cdd_supports_flag("${_cdd_bin}" "--bsd-compat" _cdd_supports_bsd_compat)
        if(_cdd_supports_bsd_compat)
            list(APPEND _opt_flags "--bsd-compat")
        endif()
    endif()
    if(TRANSFORM_LLP64_SAFE)
        list(APPEND _opt_flags "--llp64-safe")
    endif()
    if(TRANSFORM_MSVC_VER)
        list(APPEND _opt_flags "--msvc-ver=${TRANSFORM_MSVC_VER}")
    endif()
    if(TRANSFORM_VLA_MODE)
        list(APPEND _opt_flags "--vla-mode=${TRANSFORM_VLA_MODE}")
    endif()
    if(TRANSFORM_SAFE_CRT)
        list(APPEND _opt_flags "--safe-crt=${TRANSFORM_SAFE_CRT}")
    endif()
    if(TRANSFORM_EMIT_RESET_FN)
        list(APPEND _opt_flags "--emit-reset-fn=${TRANSFORM_EMIT_RESET_FN}")
    endif()
    if(TRANSFORM_EMIT_TU_RESET)
        list(APPEND _opt_flags "--emit-tu-reset")
    endif()
    if(TRANSFORM_EMIT_TU_RESET_PREFIX)
        list(APPEND _opt_flags "--emit-tu-reset-prefix=${TRANSFORM_EMIT_TU_RESET_PREFIX}")
    endif()
    foreach(_rhc IN LISTS TRANSFORM_RESET_HELPER_CALLS)
        list(APPEND _opt_flags "--reset-helper-call=${_rhc}")
    endforeach()
    foreach(_ngf IN LISTS TRANSFORM_NULL_GUARD_FNS)
        list(APPEND _opt_flags "--null-guard-fn=${_ngf}")
    endforeach()
    foreach(_tlc IN LISTS TRANSFORM_TRACK_LIFECYCLES)
        list(APPEND _opt_flags "--track-lifecycle=${_tlc}")
    endforeach()
    foreach(_hk IN LISTS TRANSFORM_HOOK_CALLS)
        list(APPEND _opt_flags "--hook-calls=${_hk}")
    endforeach()
    if(TRANSFORM_EXTRA_ARGS)
        list(APPEND _opt_flags ${TRANSFORM_EXTRA_ARGS})
    endif()

    set(_has_dll_opts FALSE)
    if(TRANSFORM_DLL_EXPORT_MACRO OR TRANSFORM_DLL_EXPORTS_GUARD OR TRANSFORM_DLL_STATIC_GUARD OR TRANSFORM_DLL_DATA_SYMBOLS)
        set(_has_dll_opts TRUE)
    endif()
    _auto_win_msvc_select_default_passes("${_target_flag}" "${_has_dll_opts}" "${_opt_flags}" _default_passes_flag)

    set(_common_args "${_target_flag}" "--with-auto-win-msvc")
    if(NOT "${_default_passes_flag}" STREQUAL "")
        list(APPEND _common_args "${_default_passes_flag}")
    endif()
    foreach(_inc_abs IN LISTS _eff_inc_dirs)
        list(APPEND _common_args "-I" "${_inc_abs}")
    endforeach()
    list(APPEND _common_args ${_opt_flags})

    file(MAKE_DIRECTORY "${TRANSFORM_OUTPUT_DIR}")
    set(_transformed_hdr_outputs "")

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
            if(NOT TRANSFORM_NO_GLOBAL_INCLUDE_DIRS)
                include_directories(BEFORE "${_inc_gen_dir}")
            endif()
        endif()
    elseif(TRANSFORM_TRANSFORM_HEADERS)
        if(NOT TRANSFORM_NO_GLOBAL_INCLUDE_DIRS)
            include_directories(BEFORE "${TRANSFORM_OUTPUT_DIR}")
        endif()
        foreach(_inc_abs IN LISTS _eff_inc_dirs)
            string(FIND "${_inc_abs}/" "${_root_dir}/" _in_root_pos)
            if(_in_root_pos EQUAL 0)
                file(GLOB _repo_hdrs "${_inc_abs}/*.h")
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

    set(_src_inc_dirs "")
    if("${_root_dir}" STREQUAL "")
        if(EXISTS "${TRANSFORM_OUTPUT_DIR}/include")
            list(APPEND _src_inc_dirs "${TRANSFORM_OUTPUT_DIR}/include")
        endif()
        list(APPEND _src_inc_dirs ${_eff_inc_dirs})
    else()
        foreach(_inc_abs IN LISTS _eff_inc_dirs)
            if("${_inc_abs}" STREQUAL "${_root_dir}")
                list(APPEND _src_inc_dirs "${TRANSFORM_OUTPUT_DIR}")
            else()
                string(FIND "${_inc_abs}/" "${_root_dir}/" _in_root_pos)
                if(_in_root_pos EQUAL 0)
                    file(RELATIVE_PATH _rel_inc_dir "${_root_dir}" "${_inc_abs}")
                    if(EXISTS "${TRANSFORM_OUTPUT_DIR}/${_rel_inc_dir}")
                        list(APPEND _src_inc_dirs "${TRANSFORM_OUTPUT_DIR}/${_rel_inc_dir}")
                    endif()
                endif()
            endif()
            list(APPEND _src_inc_dirs "${_inc_abs}")
        endforeach()
    endif()
    if(_src_inc_dirs)
        list(REMOVE_DUPLICATES _src_inc_dirs)
    endif()

    _auto_win_msvc_prepare_caller_vfork_bridge(
        "${_eff_inc_dirs}"
        "${_root_dir}"
        "${TRANSFORM_OUTPUT_DIR}"
        "${_cdd_bin}"
        "${TRANSFORM_NO_GLOBAL_INCLUDE_DIRS}"
        _caller_vfork_flags
    )

    set(_src_common_args "${_target_flag}" "--with-auto-win-msvc")
    if(NOT "${_default_passes_flag}" STREQUAL "")
        list(APPEND _src_common_args "${_default_passes_flag}")
    endif()
    if(NOT "${_caller_vfork_flags}" STREQUAL "")
        list(APPEND _src_common_args ${_caller_vfork_flags})
    endif()
    foreach(_inc_dir IN LISTS _src_inc_dirs)
        list(APPEND _src_common_args "-I" "${_inc_dir}")
    endforeach()
    list(APPEND _src_common_args ${_opt_flags})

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
        if(_src_is_generated)
            if(NOT EXISTS "${src_abs}")
                set(_has_deferred_gen TRUE)
            endif()
        elseif(EXISTS "${src_abs}")
            get_filename_component(src_abs "${src_abs}" REALPATH)
        else()
            continue()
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
            if(CMAKE_GENERATOR MATCHES "^Ninja" AND _cdd_supports_depfile)
                add_custom_command(
                    OUTPUT "${out_src}"
                    COMMAND "${_cdd_bin}" ${_src_common_args}
                        --transform-local-includes
                        --root-dir "${_root_dir}"
                        --out-dir "${TRANSFORM_OUTPUT_DIR}"
                        --depfile "${out_src}.d"
                        "${src_abs}"
                    DEPFILE "${out_src}.d"
                    DEPENDS "${src_abs}" "${_cdd_bin}"
                    COMMENT "Transforming ${src_name} via cdd-c-transform"
                    VERBATIM
                )
            else()
                add_custom_command(
                    OUTPUT "${out_src}"
                    COMMAND "${_cdd_bin}" ${_src_common_args} "${src_abs}" -o "${out_src}"
                    DEPENDS "${src_abs}" "${_cdd_bin}"
                    COMMENT "Transforming ${src_name} via cdd-c-transform"
                    VERBATIM
                )
            endif()
        else()
            if(EXISTS "${src_abs}")
                execute_process(
                    COMMAND "${_cdd_bin}" ${_src_common_args} "${src_abs}" -o "${out_src}"
                    RESULT_VARIABLE _res
                )
                if(NOT _res EQUAL 0)
                    message(FATAL_ERROR "auto_win_msvc_transform_sources failed (${_res}) for ${src_abs}")
                endif()
            endif()
            add_custom_command(
                OUTPUT "${out_src}"
                COMMAND "${_cdd_bin}" ${_src_common_args} "${src_abs}" -o "${out_src}"
                DEPENDS "${src_abs}" "${_cdd_bin}"
                COMMENT "Transforming ${src_name} via cdd-c-transform"
                VERBATIM
            )
        endif()

        list(APPEND _transformed_list "${out_src}")
    endforeach()

    if(_batch_root_srcs)
        execute_process(
            COMMAND "${_cdd_bin}" ${_src_common_args}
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
        if(NOT TRANSFORM_NO_GLOBAL_INCLUDE_DIRS)
            include_directories("${TRANSFORM_OUTPUT_DIR}")
        endif()
    endif()

    if(TRANSFORM_TARGET_NAME)
        if(TARGET "${TRANSFORM_TARGET_NAME}")
            message(FATAL_ERROR "auto_win_msvc_transform_sources TARGET_NAME '${TRANSFORM_TARGET_NAME}' already exists")
        endif()
        add_custom_target("${TRANSFORM_TARGET_NAME}" DEPENDS ${_transformed_list})
    endif()

    set(${TRANSFORM_OUTPUT_VAR} "${_transformed_list}" PARENT_SCOPE)
endfunction()

function(auto_win_msvc_transform_applet_script_mode)
    cmake_parse_arguments(APPLET
        "NORMALIZE_MAIN;MULTICALL_RENAME_STATICS;TRANSFORM_LOCAL_INCLUDES;REWRITE_ESCAPED_INCLUDES;WITH_AUTO_WIN_MSVC"
        "INPUT;OUTPUT;APPLET_ID;RENAME_MAIN;MULTICALL_PREFIX;ROOT_DIR;OUT_DIR;TARGET_PROFILE;CDD_EXECUTABLE"
        "SOURCES;INCLUDE_DIRS;EXTRA_ARGS"
        ${ARGN}
    )

    if(APPLET_CDD_EXECUTABLE)
        set(_cdd_bin "${APPLET_CDD_EXECUTABLE}")
    else()
        _auto_win_msvc_resolve_cdd_c_transform(_cdd_bin)
    endif()

    _auto_win_msvc_select_target_flag("${APPLET_TARGET_PROFILE}" "${_cdd_bin}" _target_flag)
    set(_args "${_target_flag}")
    if(APPLET_WITH_AUTO_WIN_MSVC OR NOT DEFINED APPLET_WITH_AUTO_WIN_MSVC)
        list(APPEND _args "--with-auto-win-msvc")
    endif()

    if(NOT APPLET_RENAME_MAIN AND APPLET_APPLET_ID)
        if(APPLET_MULTICALL_PREFIX)
            set(APPLET_RENAME_MAIN "${APPLET_MULTICALL_PREFIX}main")
        else()
            set(APPLET_RENAME_MAIN "fbsd_${APPLET_APPLET_ID}_main")
        endif()
    endif()
    if(NOT APPLET_MULTICALL_PREFIX AND APPLET_APPLET_ID)
        set(APPLET_MULTICALL_PREFIX "fbsd_${APPLET_APPLET_ID}_")
    endif()

    if(APPLET_RENAME_MAIN)
        list(APPEND _args "--rename-main" "${APPLET_RENAME_MAIN}")
        list(APPEND _args "--normalize-main-signature")
    elseif(APPLET_NORMALIZE_MAIN)
        list(APPEND _args "--normalize-main-signature")
    endif()
    if(APPLET_MULTICALL_PREFIX)
        list(APPEND _args "--multicall-prefix" "${APPLET_MULTICALL_PREFIX}")
    endif()
    if(APPLET_MULTICALL_RENAME_STATICS OR APPLET_APPLET_ID)
        list(APPEND _args "--multicall-rename-statics")
    endif()
    if(APPLET_TRANSFORM_LOCAL_INCLUDES)
        list(APPEND _args "--transform-local-includes")
    endif()
    if(APPLET_REWRITE_ESCAPED_INCLUDES)
        list(APPEND _args "--rewrite-escaped-relative-includes")
    endif()
    foreach(_inc IN LISTS APPLET_INCLUDE_DIRS)
        list(APPEND _args "-I" "${_inc}")
    endforeach()
    if(APPLET_EXTRA_ARGS)
        list(APPEND _args ${APPLET_EXTRA_ARGS})
    endif()

    if(APPLET_INPUT AND APPLET_OUTPUT)
        get_filename_component(_out_parent "${APPLET_OUTPUT}" DIRECTORY)
        if(_out_parent)
            file(MAKE_DIRECTORY "${_out_parent}")
        endif()
        execute_process(
            COMMAND "${_cdd_bin}" ${_args} "${APPLET_INPUT}" -o "${APPLET_OUTPUT}"
            RESULT_VARIABLE _rc
        )
        if(NOT _rc EQUAL 0)
            message(FATAL_ERROR "auto_win_msvc_transform_applet_script_mode failed (${_rc}) on ${APPLET_INPUT}")
        endif()
    elseif(APPLET_SOURCES AND APPLET_OUT_DIR)
        file(MAKE_DIRECTORY "${APPLET_OUT_DIR}")
        set(_dir_args "--out-dir" "${APPLET_OUT_DIR}")
        if(APPLET_ROOT_DIR)
            list(APPEND _dir_args "--root-dir" "${APPLET_ROOT_DIR}")
        endif()
        execute_process(
            COMMAND "${_cdd_bin}" ${_args} ${_dir_args} ${APPLET_SOURCES}
            RESULT_VARIABLE _rc
        )
        if(NOT _rc EQUAL 0)
            message(FATAL_ERROR "auto_win_msvc_transform_applet_script_mode batch failed (${_rc}) into ${APPLET_OUT_DIR}")
        endif()
    else()
        message(FATAL_ERROR "auto_win_msvc_transform_applet_script_mode requires INPUT+OUTPUT or SOURCES+OUT_DIR")
    endif()
endfunction()

function(auto_win_msvc_generate_autoconf_header)
    cmake_parse_arguments(AC
        "WITH_AUTO_WIN_MSVC"
        "TEMPLATE;INPUT;OUTPUT;CONFIG_GUARD;GUARD_NAME;EXTRACT_AC_INIT;TARBALL_VERSION;TARGET_PROFILE;CDD_EXECUTABLE"
        "DEFINES;UNDEFS;PREPEND_INCLUDES;APPEND_INCLUDES;INCLUDE_DIRS;EXTRA_ARGS"
        ${ARGN}
    )

    set(_in_file "${AC_TEMPLATE}")
    if("${_in_file}" STREQUAL "")
        set(_in_file "${AC_INPUT}")
    endif()
    if("${_in_file}" STREQUAL "" OR "${AC_OUTPUT}" STREQUAL "")
        message(FATAL_ERROR "auto_win_msvc_generate_autoconf_header requires TEMPLATE (or INPUT) and OUTPUT")
    endif()

    if(AC_CDD_EXECUTABLE)
        set(_cdd_bin "${AC_CDD_EXECUTABLE}")
    else()
        _auto_win_msvc_resolve_cdd_c_transform(_cdd_bin)
    endif()

    _auto_win_msvc_select_target_flag("${AC_TARGET_PROFILE}" "${_cdd_bin}" _target_flag)
    set(_args "${_target_flag}" "--autoconf-config-h" "--passes=gnulib")
    if(AC_WITH_AUTO_WIN_MSVC)
        list(APPEND _args "--with-auto-win-msvc")
    endif()

    set(_guard "${AC_CONFIG_GUARD}")
    if("${_guard}" STREQUAL "")
        set(_guard "${AC_GUARD_NAME}")
    endif()
    if(NOT "${_guard}" STREQUAL "")
        list(APPEND _args "--config-guard=${_guard}")
    endif()
    if(AC_EXTRACT_AC_INIT)
        list(APPEND _args "--extract-ac-init=${AC_EXTRACT_AC_INIT}")
    endif()
    if(AC_TARBALL_VERSION)
        list(APPEND _args "--tarball-version=${AC_TARBALL_VERSION}")
    endif()
    foreach(_def IN LISTS AC_DEFINES)
        list(APPEND _args "--define=${_def}")
    endforeach()
    foreach(_und IN LISTS AC_UNDEFS)
        list(APPEND _args "--undef=${_und}")
    endforeach()
    foreach(_pre IN LISTS AC_PREPEND_INCLUDES)
        list(APPEND _args "--prepend-include=${_pre}")
    endforeach()
    foreach(_app IN LISTS AC_APPEND_INCLUDES)
        list(APPEND _args "--append-include=${_app}")
    endforeach()
    foreach(_inc IN LISTS AC_INCLUDE_DIRS)
        list(APPEND _args "-I" "${_inc}")
    endforeach()
    if(AC_EXTRA_ARGS)
        list(APPEND _args ${AC_EXTRA_ARGS})
    endif()

    get_filename_component(_out_parent "${AC_OUTPUT}" DIRECTORY)
    if(_out_parent)
        file(MAKE_DIRECTORY "${_out_parent}")
    endif()

    execute_process(
        COMMAND "${_cdd_bin}" ${_args} "${_in_file}" -o "${AC_OUTPUT}"
        RESULT_VARIABLE _rc
    )
    if(NOT _rc EQUAL 0)
        message(FATAL_ERROR "auto_win_msvc_generate_autoconf_header failed (${_rc}) on ${_in_file}")
    endif()
endfunction()

function(auto_win_msvc_instantiate_gnulib_headers)
    cmake_parse_arguments(GL
        "GNULIB_DEFAULT_ZERO;GLIBC_TO_GNULIB;WITH_AUTO_WIN_MSVC"
        "TEMPLATE;INPUT;OUTPUT;OUT_DIR;ROOT_DIR;SNIPPET_DIR;GNULIB_SNIPPET_DIR;SUBST_FILE;TARGET_PROFILE;CDD_EXECUTABLE"
        "TEMPLATES;SUBSTS;DEFINES;UNDEFS;PREPEND_INCLUDES;APPEND_INCLUDES;INCLUDE_DIRS;EXTRA_ARGS"
        ${ARGN}
    )

    if(GL_CDD_EXECUTABLE)
        set(_cdd_bin "${GL_CDD_EXECUTABLE}")
    else()
        _auto_win_msvc_resolve_cdd_c_transform(_cdd_bin)
    endif()

    _auto_win_msvc_select_target_flag("${GL_TARGET_PROFILE}" "${_cdd_bin}" _target_flag)
    _auto_win_msvc_select_default_passes("${_target_flag}" FALSE "${GL_EXTRA_ARGS}" _gl_default_passes)
    if("${_gl_default_passes}" STREQUAL "--passes=c_lowering")
        set(_args "${_target_flag}" "--passes=gnulib,c_lowering")
    else()
        set(_args "${_target_flag}" "--passes=gnulib,gnu,c_lowering,msvc_port")
    endif()
    if(GL_WITH_AUTO_WIN_MSVC OR NOT DEFINED GL_WITH_AUTO_WIN_MSVC)
        list(APPEND _args "--with-auto-win-msvc")
    endif()
    if(GL_GNULIB_DEFAULT_ZERO)
        list(APPEND _args "--gnulib-default-zero")
    endif()
    if(GL_GLIBC_TO_GNULIB)
        list(APPEND _args "--glibc-to-gnulib")
    endif()

    set(_snip_dir "${GL_SNIPPET_DIR}")
    if("${_snip_dir}" STREQUAL "")
        set(_snip_dir "${GL_GNULIB_SNIPPET_DIR}")
    endif()
    if(NOT "${_snip_dir}" STREQUAL "")
        list(APPEND _args "--gnulib-snippet-dir=${_snip_dir}")
    endif()
    if(GL_SUBST_FILE)
        list(APPEND _args "--subst-file=${GL_SUBST_FILE}")
    endif()
    foreach(_sub IN LISTS GL_SUBSTS)
        list(APPEND _args "--subst=${_sub}")
    endforeach()
    foreach(_def IN LISTS GL_DEFINES)
        list(APPEND _args "--define=${_def}")
    endforeach()
    foreach(_und IN LISTS GL_UNDEFS)
        list(APPEND _args "--undef=${_und}")
    endforeach()
    foreach(_pre IN LISTS GL_PREPEND_INCLUDES)
        list(APPEND _args "--prepend-include=${_pre}")
    endforeach()
    foreach(_app IN LISTS GL_APPEND_INCLUDES)
        list(APPEND _args "--append-include=${_app}")
    endforeach()
    foreach(_inc IN LISTS GL_INCLUDE_DIRS)
        list(APPEND _args "-I" "${_inc}")
    endforeach()
    if(GL_EXTRA_ARGS)
        list(APPEND _args ${GL_EXTRA_ARGS})
    endif()

    set(_single_in "${GL_TEMPLATE}")
    if("${_single_in}" STREQUAL "")
        set(_single_in "${GL_INPUT}")
    endif()

    if(NOT "${_single_in}" STREQUAL "" AND NOT "${GL_OUTPUT}" STREQUAL "")
        get_filename_component(_out_parent "${GL_OUTPUT}" DIRECTORY)
        if(_out_parent)
            file(MAKE_DIRECTORY "${_out_parent}")
        endif()
        execute_process(
            COMMAND "${_cdd_bin}" ${_args} "${_single_in}" -o "${GL_OUTPUT}"
            RESULT_VARIABLE _rc
        )
        if(NOT _rc EQUAL 0)
            message(FATAL_ERROR "auto_win_msvc_instantiate_gnulib_headers failed (${_rc}) on ${_single_in}")
        endif()
    elseif(GL_TEMPLATES)
        foreach(_spec IN LISTS GL_TEMPLATES)
            string(FIND "${_spec}" ":" _colon_pos)
            set(_pair_in "")
            set(_pair_out "")
            if(_colon_pos GREATER 1)
                string(SUBSTRING "${_spec}" 0 ${_colon_pos} _cand_in)
                math(EXPR _rest_pos "${_colon_pos} + 1")
                string(SUBSTRING "${_spec}" ${_rest_pos} -1 _cand_out)
                if(EXISTS "${_cand_in}")
                    set(_pair_in "${_cand_in}")
                    set(_pair_out "${_cand_out}")
                endif()
            endif()
            if(NOT "${_pair_in}" STREQUAL "" AND NOT "${_pair_out}" STREQUAL "")
                get_filename_component(_out_parent "${_pair_out}" DIRECTORY)
                if(_out_parent)
                    file(MAKE_DIRECTORY "${_out_parent}")
                endif()
                execute_process(
                    COMMAND "${_cdd_bin}" ${_args} "${_pair_in}" -o "${_pair_out}"
                    RESULT_VARIABLE _rc
                )
                if(NOT _rc EQUAL 0)
                    message(FATAL_ERROR "auto_win_msvc_instantiate_gnulib_headers failed (${_rc}) on ${_pair_in}")
                endif()
            elseif(GL_OUT_DIR)
                file(MAKE_DIRECTORY "${GL_OUT_DIR}")
                set(_dir_args "--out-dir" "${GL_OUT_DIR}")
                if(GL_ROOT_DIR)
                    list(APPEND _dir_args "--root-dir" "${GL_ROOT_DIR}")
                endif()
                execute_process(
                    COMMAND "${_cdd_bin}" ${_args} ${_dir_args} "${_spec}"
                    RESULT_VARIABLE _rc
                )
                if(NOT _rc EQUAL 0)
                    message(FATAL_ERROR "auto_win_msvc_instantiate_gnulib_headers failed (${_rc}) on ${_spec}")
                endif()
            else()
                message(FATAL_ERROR "auto_win_msvc_instantiate_gnulib_headers TEMPLATES item '${_spec}' requires <in>:<out> or OUT_DIR")
            endif()
        endforeach()
    else()
        message(FATAL_ERROR "auto_win_msvc_instantiate_gnulib_headers requires TEMPLATE+OUTPUT or TEMPLATES")
    endif()
endfunction()
