cmake_minimum_required(VERSION 3.15)
project(PathFinding)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# WebAssembly specific settings
set(CMAKE_SYSTEM_NAME Emscripten)
set(CMAKE_C_COMPILER emcc)
set(CMAKE_CXX_COMPILER em++)

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -s WASM=1 -s EXPORTED_RUNTIME_METHODS='[\"ccall\",\"cwrap\",\"UTF8ToString\",\"_malloc\",\"_free\"]' -s ALLOW_MEMORY_GROWTH=1 -s MODULARIZE=1 -s EXPORT_NAME='createModule'")

# Source files
add_executable(dijkstra_wasm dijkstra.cpp)

# Set output
set_target_properties(dijkstra_wasm PROPERTIES
    SUFFIX ".js"
    LINK_FLAGS "-o dijkstra.js"
)
