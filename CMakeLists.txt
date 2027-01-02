cmake_minimum_required(VERSION 3.23)
project(ray_tracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(nlohmann_json CONFIG REQUIRED)

add_executable(ray_tracer
    src/main.cpp
    src/image.cpp
    src/sphere.cpp
    src/hittable.cpp
    src/hittable_list.cpp
    src/camera.cpp
    src/utils.cpp
    src/material.cpp
    src/lambertian.cpp
    src/metal.cpp
    src/dielectric.cpp
    src/scene_parser.cpp
    src/emissive.cpp
    src/aabb.cpp
    src/bvh.cpp
)

target_link_libraries(ray_tracer PUBLIC nlohmann_json::nlohmann_json)
