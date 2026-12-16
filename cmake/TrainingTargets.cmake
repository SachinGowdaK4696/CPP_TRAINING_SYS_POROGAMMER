include(CheckCXXSourceCompiles)
find_package(Threads REQUIRED)

add_library(training_flags INTERFACE)
target_compile_features(training_flags INTERFACE cxx_std_17)
target_compile_options(training_flags INTERFACE -Wall -Wextra -Wpedantic)

add_library(training_threads INTERFACE)
target_link_libraries(training_threads INTERFACE Threads::Threads)

add_library(training_filesystem INTERFACE)
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.1)
  target_link_libraries(training_filesystem INTERFACE stdc++fs)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
  target_link_libraries(training_filesystem INTERFACE c++fs)
endif()

set(CMAKE_REQUIRED_FLAGS "-std=c++17")
check_cxx_source_compiles("
#include <filesystem>
int main() {
  return std::filesystem::path{\"x\"}.empty() ? 0 : 0;
}
" CPPTRAINING_FS_NO_LIB)
if(NOT CPPTRAINING_FS_NO_LIB)
  set(CMAKE_REQUIRED_LIBRARIES stdc++fs)
  check_cxx_source_compiles("
#include <filesystem>
int main() {
  return std::filesystem::path{\"x\"}.empty() ? 0 : 0;
}
" CPPTRAINING_FS_WITH_STDCPPFS)
  if(CPPTRAINING_FS_WITH_STDCPPFS)
    target_link_libraries(training_filesystem INTERFACE stdc++fs)
  endif()
  unset(CMAKE_REQUIRED_LIBRARIES)
endif()
unset(CMAKE_REQUIRED_FLAGS)

function(_training_apply_flags target)
  target_link_libraries(${target} PRIVATE training_flags)
  if(CPPTRAINING_SANITIZERS)
    target_compile_options(${target} PRIVATE
      -fsanitize=address,undefined
      -fno-omit-frame-pointer)
    target_link_options(${target} PRIVATE -fsanitize=address,undefined)
  endif()
endfunction()

function(add_training_example topic source)
  get_filename_component(_name "${source}" NAME_WE)
  get_filename_component(_dir "${source}" DIRECTORY)
  get_filename_component(_kind "${_dir}" NAME)
  if(_kind STREQUAL "" OR _kind STREQUAL ".")
    set(_kind "src")
  endif()
  set(_target "${topic}_${_kind}_${_name}")
  add_executable(${_target} ${source})
  _training_apply_flags(${_target})
  set(TRAINING_LAST_TARGET "${_target}" PARENT_SCOPE)
endfunction()

function(add_training_program topic name)
  set(_target "${topic}_${name}")
  add_executable(${_target} ${ARGN})
  _training_apply_flags(${_target})
  set(TRAINING_LAST_TARGET "${_target}" PARENT_SCOPE)
endfunction()

if(CPPTRAINING_TESTS)
  find_package(GTest QUIET)
  if(NOT GTest_FOUND)
    include(FetchContent)
    if(CMAKE_VERSION VERSION_GREATER_EQUAL "3.24")
      FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
      )
    else()
      FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz
      )
    endif()
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)
  endif()
endif()

function(add_training_test topic name)
  if(NOT CPPTRAINING_TESTS)
    return()
  endif()
  set(_target "${topic}_${name}")
  add_executable(${_target} ${ARGN})
  _training_apply_flags(${_target})
  if(TARGET GTest::gtest_main)
    target_link_libraries(${_target} PRIVATE GTest::gtest_main)
    if(TARGET GTest::gmock)
      target_link_libraries(${_target} PRIVATE GTest::gmock)
    endif()
  elseif(TARGET gtest_main)
    target_link_libraries(${_target} PRIVATE gtest_main)
    if(TARGET gmock)
      target_link_libraries(${_target} PRIVATE gmock)
    endif()
  else()
    message(FATAL_ERROR "Google Test was not found for target ${_target}")
  endif()
  add_test(NAME ${_target} COMMAND ${_target})
  set(TRAINING_LAST_TARGET "${_target}" PARENT_SCOPE)
endfunction()
