# Builds every tutorial program of the learning path (docs/tutorials/code/*.cpp) against an installed pulsar-uikit:
#   cmake -S docs/tutorials -B build/tutorials -G Ninja && cmake --build build/tutorials
# docs/tutorials/check.sh does this and also runs each program for a few frames in a private headless session.
# This file is also the model that the tutorial pages explain, line by line.
cmake_minimum_required(VERSION 3.21)
project(uikit-tutorials CXX)
find_package(uikit REQUIRED)
file(GLOB sources CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/code/*.cpp)
foreach(src IN LISTS sources)
  get_filename_component(name ${src} NAME_WE)
  add_executable(tutorial-${name} ${src})
  target_link_libraries(tutorial-${name} PRIVATE uikit::uikit)
  # Tutorial 6 plays media: it also needs the media library.
  if(name MATCHES "media|player")
    target_link_libraries(tutorial-${name} PRIVATE uikit::media)
  endif()
endforeach()
