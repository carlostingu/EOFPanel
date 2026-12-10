cmake_minimum_required(VERSION 3.20)

project(eofpanel
  VERSION 1.0.0
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(eofpanel
  src/main.cpp
  src/process.cpp
  src/memory.cpp
  src/cheat.cpp
)

target_include_directories(eofpanel PRIVATE
  src
)
