cmake_minimum_required(VERSION 3.18)
project(PointCloudProcessor VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Open3D REQUIRED)
find_package(yaml-cpp REQUIRED)

add_library(pipeline_lib STATIC
    src/Loader.cpp
    src/Preprocessor.cpp
    src/NormalEstimator.cpp
    src/ClusterExtractor.cpp
    src/Visualizer.cpp
    src/PointCloudProcessor.cpp
)

target_include_directories(pipeline_lib PUBLIC include)
target_link_libraries(pipeline_lib PUBLIC Open3D::Open3D yaml-cpp)

add_executable(point_cloud_pipeline src/main.cpp)
target_link_libraries(point_cloud_pipeline PRIVATE pipeline_lib)

configure_file(${CMAKE_SOURCE_DIR}/config.yaml ${CMAKE_BINARY_DIR}/config.yaml COPYONLY)

enable_testing()
find_package(GTest REQUIRED)

add_executable(run_tests tests/test_pipeline.cpp)
target_link_libraries(run_tests PRIVATE pipeline_lib GTest::GTest GTest::Main)

add_test(NAME PipelineTests COMMAND run_tests)