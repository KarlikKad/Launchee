cmake_minimum_required(VERSION 3.16)
project(launcher CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

option(LAUNCHER_STATIC_STDLIB "Link libstdc++ and libgcc statically (used for AppImage builds)" OFF)

find_package(SDL2 REQUIRED)
if(NOT TARGET SDL2::SDL2)  # older SDL2 packages only set variables
  add_library(SDL2::SDL2 INTERFACE IMPORTED)
  target_include_directories(SDL2::SDL2 INTERFACE ${SDL2_INCLUDE_DIRS})
  target_link_libraries(SDL2::SDL2 INTERFACE ${SDL2_LIBRARIES})
endif()

find_package(SDL2_ttf QUIET)
if(NOT TARGET SDL2_ttf::SDL2_ttf)  # some distros ship SDL2_ttf without CMake files
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(SDL2_TTF REQUIRED IMPORTED_TARGET SDL2_ttf)
  add_library(SDL2_ttf::SDL2_ttf INTERFACE IMPORTED)
  target_link_libraries(SDL2_ttf::SDL2_ttf INTERFACE PkgConfig::SDL2_TTF)
endif()

find_package(SDL2_image QUIET)
if(NOT TARGET SDL2_image::SDL2_image)
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(SDL2_IMAGE REQUIRED IMPORTED_TARGET SDL2_image)
  add_library(SDL2_image::SDL2_image INTERFACE IMPORTED)
  target_link_libraries(SDL2_image::SDL2_image INTERFACE PkgConfig::SDL2_IMAGE)
endif()

find_package(nlohmann_json REQUIRED)

add_executable(launcher src/main.cpp src/launch.cpp src/config.cpp src/ui.cpp src/filebrowser.cpp src/screens.cpp src/settings.cpp src/installed.cpp src/icons.cpp src/textfit.cpp)
target_link_libraries(launcher PRIVATE SDL2::SDL2 SDL2_ttf::SDL2_ttf SDL2_image::SDL2_image nlohmann_json::nlohmann_json)
if(LAUNCHER_STATIC_STDLIB)
  target_link_options(launcher PRIVATE -static-libstdc++ -static-libgcc)
endif()

install(TARGETS launcher RUNTIME DESTINATION bin)
