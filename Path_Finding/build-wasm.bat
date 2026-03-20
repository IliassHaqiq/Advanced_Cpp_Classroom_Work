@echo off
REM Windows batch script to build WebAssembly module
REM Make sure Emscripten is installed and emcc is in PATH

echo Building WebAssembly module...
emcc -O3 -std=c++17 -s WASM=1 -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap","UTF8ToString","_malloc","_free"]' -s ALLOW_MEMORY_GROWTH=1 -s MODULARIZE=1 -s EXPORT_NAME='createModule' --bind dijkstra.cpp -o public/dijkstra.js

if %ERRORLEVEL% EQU 0 (
    echo Build successful! Files created in public/
) else (
    echo Build failed! Make sure Emscripten is installed and emcc is in PATH.
    pause
)
