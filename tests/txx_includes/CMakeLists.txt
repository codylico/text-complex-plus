cmake_minimum_required(VERSION 3.12)
project(tcmplx_accessP_txx_includes CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

get_filename_component(access_dir
  "${CMAKE_CURRENT_SOURCE_DIR}/../../include/text-complex-plus/access"
  ABSOLUTE)
file(GLOB implementation_files "${access_dir}/*.txx")
if (NOT implementation_files)
  message(FATAL_ERROR "No template implementation files found")
endif ()

foreach(implementation IN LISTS implementation_files)
  get_filename_component(name "${implementation}" NAME_WE)
  set(header "${access_dir}/${name}.hpp")

  # Including the public header must work, including when repeated.
  set(header_test "${CMAKE_CURRENT_BINARY_DIR}/${name}_header.cpp")
  file(WRITE "${header_test}"
    "#include \"${header}\"\n#include \"${header}\"\n#include \"${implementation}\"\n")
  try_compile(header_ok "${CMAKE_CURRENT_BINARY_DIR}/${name}_header"
    "${header_test}" OUTPUT_VARIABLE output)
  if (NOT header_ok)
    message(FATAL_ERROR "Failed to include ${name}.hpp:\n${output}")
  endif ()

  # A direct include must fail with the intended diagnostic, not just
  # an unrelated compilation error.
  set(direct_test "${CMAKE_CURRENT_BINARY_DIR}/${name}_direct.cpp")
  file(WRITE "${direct_test}" "#include \"${implementation}\"\n")
  try_compile(direct_ok "${CMAKE_CURRENT_BINARY_DIR}/${name}_direct"
    "${direct_test}" OUTPUT_VARIABLE output)
  string(FIND "${output}" "Use ${name}.hpp instead." diagnostic)
  if (direct_ok OR diagnostic EQUAL -1)
    message(FATAL_ERROR "Expected a direct-include error for ${name}.txx:\n${output}")
  endif ()
  message(STATUS "Verified ${name}.hpp / ${name}.txx")
endforeach ()
