cmake_minimum_required(VERSION 3.10)
project(ShapeFitting LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_TESTS "Build test executables" ON)
option(USE_OPENCV "Enable OpenCV for visualization" ON)

# Dependencies
find_package(Eigen3 REQUIRED)

include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${EIGEN3_INCLUDE_DIR}
)

# Optional: OpenCV for visualizations
if(USE_OPENCV)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(OPENCV REQUIRED opencv4)

    include_directories(${OPENCV_INCLUDE_DIRS})
    link_directories(${OPENCV_LIBRARY_DIRS})
    add_definitions(-DUSE_OPENCV)
endif()

set(COMMON_SRCS
    src/data_helper/data.cpp
    src/data_generator/data_generator.cpp
    src/tools/visualiser.cpp
    src/lm/circle.cpp
    src/lm/ellipse.cpp
    src/lm/rectangle.cpp
    src/lm/curve_fitting_template.cpp
)

if(BUILD_TESTS)
    # Circle test
    add_executable(circle_test tests/circle_test.cpp ${COMMON_SRCS})
    if(USE_OPENCV)
        target_link_libraries(circle_test PRIVATE ${OPENCV_LIBRARIES})
    endif()

    # Ellipse test
    add_executable(ellipse_test tests/ellipse_test.cpp ${COMMON_SRCS})
    if(USE_OPENCV)
        target_link_libraries(ellipse_test PRIVATE ${OPENCV_LIBRARIES})
    endif()

    # Rectangle test
    add_executable(rectangle_test tests/rectangle_test.cpp ${COMMON_SRCS})
    if(USE_OPENCV)
        target_link_libraries(rectangle_test PRIVATE ${OPENCV_LIBRARIES})
    endif()
endif()
