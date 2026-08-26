###
# Functions:
#   cybel_add_cppcheck_target(ADD_CYBEL_DEFAULTS,NO_PROJECT,CXX_V : int?,ARGS : string[]?)
#
# @author Bradley Whited
###

# TODO: cybel_add_appimage_target()
# TODO: cybel_add_check_macos_bundle_target()
# TODO: cybel_add_iwyu_target() with CMake script?
#       - So this could just config the Iwyu.cmake.in into CMAKE_BINARY_DIR/cybel/Iwyu.cmake.
#         Then the user can run it on the command line using `cmake -P build/default/cybel/Iwyu.cmake`.
# TODO: cybel_add_run_target()
#       - Don't use in EkoScape, but just test it there once, or test in Cybel examples/.

include_guard(GLOBAL)

# Adds custom target `cppcheck`.
#
# Must enable `CMAKE_EXPORT_COMPILE_COMMANDS`.
# Tries to use `find_program(CPPCHECK_EXE)` and falls back to `cppcheck` if not found/set.
#
# @arg ADD_CYBEL_DEFAULTS - Add Cybel Engine's default suppressions.
#      - Useful if using Cybel Engine as a non-system library.
# @arg NO_PROJECT - Don't add `--project` option with `compile_commands.json`.
# @arg CXX_V : int? - C++ version to use.
#      - Default: `CMAKE_CXX_STANDARD` if set.
#      - Example: CXX_V 20
# @arg ARGS : string[]? - Options to pass to Cppcheck.
#      - Example: ARGS --suppress=checkersReport --suppress=missingInclude
function(cybel_add_cppcheck_target)
  cmake_parse_arguments(PARSE_ARGV 0 arg
      # Flags.
      "ADD_CYBEL_DEFAULTS;NO_PROJECT"
      # One-value opts.
      "CXX_V"
      # Multi-value opts.
      "ARGS"
  )

  set(default_exe "cppcheck")
  # If the var is defined, uses the var instead of searching.
  find_program(CPPCHECK_EXE NAMES "${default_exe}")

  if(NOT CPPCHECK_EXE)
    set(CPPCHECK_EXE "${default_exe}")
  endif()

  set(cppcheck_dir "${CMAKE_BINARY_DIR}/cppcheck")
  set(cppcheck_build_dir "${cppcheck_dir}/build")

  if(EXISTS "${CMAKE_BINARY_DIR}" AND NOT EXISTS "${cppcheck_build_dir}")
    file(MAKE_DIRECTORY "${cppcheck_build_dir}")
  endif()

  set(cppcheck_args "")

  if(NOT arg_CXX_V AND CMAKE_CXX_STANDARD)
    set(arg_CXX_V "${CMAKE_CXX_STANDARD}")
  endif()
  if(arg_CXX_V)
    list(APPEND cppcheck_args "--std=c++${arg_CXX_V}")
  endif()

  list(APPEND cppcheck_args
      --quiet --inline-suppr
      --enable=all --check-level=exhaustive --inconclusive
      --platform=native "--language=c++"

      "--relative-paths=${CMAKE_CURRENT_SOURCE_DIR}"
      "--checkers-report=${cppcheck_dir}/checkers_report.txt"
      "--cppcheck-build-dir=${cppcheck_build_dir}"
  )

  if(arg_ADD_CYBEL_DEFAULTS)
    list(APPEND cppcheck_args
        --suppress=checkersReport
        --suppress=functionConst
        --suppress=functionStatic
        --suppress=missingInclude
        --suppress=missingIncludeSystem
#        "--suppress=noExplicitConstructor:src/cybel/types/"
        --suppress=shadowFunction
        --suppress=unknownMacro # For Emscripten: EM_ASM(), etc.
        --suppress=unmatchedSuppression
        --suppress=unsignedLessThanZero
        --suppress=unusedFunction
#        --suppress=unusedPrivateFunction
#        --suppress=useStlAlgorithm
#        --suppress=variableScope
    )
  endif()

  list(APPEND cppcheck_args ${arg_ARGS})

  if(NOT arg_NO_PROJECT)
    list(APPEND cppcheck_args
#        "-I=${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/include"
#        "-I=${CMAKE_CURRENT_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/include"
#        "${SRC_DIR}"
        "--project=${CMAKE_BINARY_DIR}/compile_commands.json"
    )
  endif()

  add_custom_target(cppcheck
      COMMAND "${CPPCHECK_EXE}" ${cppcheck_args}
      WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
      USES_TERMINAL
      VERBATIM
  )
endfunction()
