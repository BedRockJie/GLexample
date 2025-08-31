cmake_minimum_required(VERSION 3.16)
project(GLexample VERSION 1.0 LANGUAGES CXX)

# Require C++17 or newer
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Add source and include directories

# Include project headers
include_directories(${PROJECT_SOURCE_DIR}/include)
# Include GLAD and GLFW headers
include_directories(${PROJECT_SOURCE_DIR}/deps/include)

# Collect all source files (cpp and glad.c)
file(GLOB SOURCES ${PROJECT_SOURCE_DIR}/src/*.cpp ${PROJECT_SOURCE_DIR}/src/*.c)

# Ensure glad.c is compiled as C
set_source_files_properties(${PROJECT_SOURCE_DIR}/src/glad.c PROPERTIES LANGUAGE C)

# Define executable
add_executable(GLexample ${SOURCES})

# Link GLFW (static or dynamic)
if(MSVC)
    set(GLFW_LIB_DIR "${PROJECT_SOURCE_DIR}/deps/lib-vc2022")
    target_link_directories(GLexample PRIVATE ${GLFW_LIB_DIR})
    target_link_libraries(GLexample PRIVATE glfw3.lib opengl32.lib)
endif()

# MSVC-specific flags
if(MSVC)
    target_compile_options(GLexample PRIVATE /W4 /permissive- /EHsc /source-charset:utf-8 /execution-charset:utf-8)
endif()

# Install target (optional)
install(TARGETS GLexample RUNTIME DESTINATION bin)
