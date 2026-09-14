cmake_minimum_required(VERSION 3.16)
project(Bandit)

set(CMAKE_C_STANDARD 11)

add_executable(app
    src/main.c
	src/stylesheet.c
	src/glad.c
	src/arena.c
	src/renderer.c
	src/window.c
	src/rogue/rogue.c
)

target_compile_options(app PRIVATE -Wall -Wextra)


target_include_directories(app PRIVATE include)

find_package(glfw3 REQUIRED)
find_package(cglm CONFIG REQUIRED)

target_link_libraries(app
	glfw
	cglm::cglm
)
