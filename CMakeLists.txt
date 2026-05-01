cmake_minimum_required(VERSION 3.22.1)
project(support_minimization)
set(CGAL_DO_NOT_WARN_ABOUT_CMAKE_BUILD_TYPE TRUE)

#CGAL_Qt6 is needed for the drawing.
find_package(CGAL REQUIRED OPTIONAL_COMPONENTS Qt6)
if (NOT CGAL_FOUND)
  message(FATAL_ERROR "CGAL not found")
endif ()
if(CGAL_Qt6_FOUND)
  #required to use basic_viewer
  add_definitions(-DCGAL_USE_BASIC_VIEWER -DQT6_NO_KEYWORDS)
else()
  message(FATAL_ERROR "qt6 not found")
endif()
#create the executable of the application
add_executable(support_minimization src/main.cpp src/SupportsCalc.cpp src/Presentation.cpp src/BVH.cpp src/OrientationOptimizer.cpp)
if(CGAL_Qt6_FOUND)
  #link it with the required CGAL libraries
  target_link_libraries(support_minimization PUBLIC CGAL::CGAL_Qt6)
else()
  message(FATAL_ERROR "qt6 not found")
endif()
#end of the file
