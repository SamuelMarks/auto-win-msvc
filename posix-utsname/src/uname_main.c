#ifndef AUTO_WIN_MSVC_MEGA_LIBRARY
/**
 * @file uname_main.c
 * @brief Command-line utility emulating uname.
 */

/* clang-format off */
#include "posix-utsname.h"
#include <stdio.h>
/* clang-format on */

/**
 * @brief Entry point for uname utility.
 * @param argc Number of command-line arguments.
 * @param argv Command-line arguments.
 * @return 0 on success, non-zero on failure.
 */
int main(int argc, char **argv) {
  auto_win_msvc_error_t rc;
  (void)argc;
  (void)argv;
  rc = posix_utsname_print_sysname(NULL);
  return (int)(rc != AUTO_WIN_MSVC_SUCCESS);
}

#endif
/** @brief Typedef make_iso_compilers_happy_uname_main. */
typedef int make_iso_compilers_happy_uname_main;
