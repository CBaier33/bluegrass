cmake_minimum_required(VERSION 3.15)
project(bluegrass)

find_package(ftxui REQUIRED)

add_executable(bluegrass main.cpp)

target_link_libraries(bluegrass
  PRIVATE ftxui::screen
  PRIVATE ftxui::dom
  PRIVATE ftxui::component
)

