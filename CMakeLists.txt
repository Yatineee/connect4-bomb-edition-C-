cmake_minimum_required(VERSION 3.16)
project(connect4bomb LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 可执行文件及其所有源文件
add_executable(connect4
  src/main.cpp
  src/app/GameApp.cpp
  src/app/DemoRunner.cpp
  src/app/Game.cpp
  src/app/ConsoleObserver.cpp
  src/domain/Board.cpp
  src/domain/Player.cpp
  src/domain/RandomBombPolicy.cpp
  src/domain/SequenceBombPolicy.cpp
)

target_include_directories(connect4 PRIVATE
  ${CMAKE_SOURCE_DIR}/include
)
