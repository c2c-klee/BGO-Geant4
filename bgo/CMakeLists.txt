cmake_minimum_required(VERSION 3.16)                      # minimum CMake version needed
project(BGO)                                              # project name

find_package(Geant4 REQUIRED ui_all vis_all)              # find Geant4 with UI and visualization
include(${Geant4_USE_FILE})                               # import Geant4 compiler flags / include paths

file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)         # all source files in src/
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)     # all header files in include/
include_directories(${PROJECT_SOURCE_DIR}/include)        # so #include "X.hh" works

add_executable(BGO main.cc ${sources} ${headers})         # build the program called BGO
target_link_libraries(BGO ${Geant4_LIBRARIES})            # link Geant4 libraries
# run_cerenkov_only.mac run_scint_only.mac run_electron.mac
# copy the macro files into the build folder so you can run them from there
foreach(m run.mac vis.mac )
  configure_file(${PROJECT_SOURCE_DIR}/${m} ${PROJECT_BINARY_DIR}/${m} COPYONLY)
endforeach()
