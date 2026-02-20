cmake_minimum_required(VERSION 3.16)
project(oop_lab_7)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Werror=maybe-uninitialized")

include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

include_directories(${PROJECT_SOURCE_DIR}/include)

add_library(npc_lib
    src/elf.cpp
    src/knight.cpp
    src/druid.cpp
    src/npc.cpp
    src/factory.cpp
)

add_executable(07_lab_app main.cpp)
target_link_libraries(07_lab_app PRIVATE npc_lib)

enable_testing()
add_executable(run_tests test/test_logic.cpp)
target_link_libraries(run_tests
    PRIVATE
      npc_lib
      gtest_main
)

add_test(NAME unit_tests COMMAND run_tests)