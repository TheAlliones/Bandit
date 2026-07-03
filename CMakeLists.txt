cmake_minimum_required(VERSION 3.16)
project(Bandit)

set(CMAKE_C_STANDARD 11)

add_executable(app
    src/main.c
	src/glad.c
	src/arena.c
	src/renderer.c
)

target_include_directories(app PRIVATE include)

find_package(glfw3 REQUIRED)
find_package(cglm CONFIG REQUIRED)

target_link_libraries(app glfw cglm::cglm)
