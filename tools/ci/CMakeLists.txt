# Standalone tests for original host code; never require an Xbox XBE or game assets.
cmake_minimum_required(VERSION 3.20)
project(cod_source_regression LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
enable_testing()

set(cod_tests damage_rules dev_rules capture_path pc_prompts pc_save_text stage_select fairy_push view_distance texture_pack_mips texture_lookup)
if(WIN32)
  list(APPEND cod_tests shader_disk_cache texture_pack_png)
endif()

foreach(test_name IN LISTS cod_tests)
  add_executable(test_${test_name} ../test_${test_name}.cpp)
  if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    target_compile_options(test_${test_name} PRIVATE -Wall -Wextra -Werror)
  endif()
  # These standalone tests use assert; keep assertions active in Release.
  if(MSVC)
    target_compile_options(test_${test_name} PRIVATE /UNDEBUG)
  else()
    target_compile_options(test_${test_name} PRIVATE -UNDEBUG)
  endif()
  add_test(NAME ${test_name} COMMAND test_${test_name})
endforeach()

if(WIN32)
  target_link_libraries(test_shader_disk_cache PRIVATE d3dcompiler advapi32)
  set_tests_properties(shader_disk_cache PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../..")
  target_link_libraries(test_texture_pack_png PRIVATE windowscodecs ole32)
endif()
