# Makefile for building WebAssembly module

EMCC = emcc
CXXFLAGS = -O3 -std=c++17
WASM_FLAGS = -s WASM=1 \
             -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap","UTF8ToString","_malloc","_free"]' \
             -s ALLOW_MEMORY_GROWTH=1 \
             -s MODULARIZE=1 \
             -s EXPORT_NAME='createModule' \
             --bind

TARGET = public/dijkstra.js
SOURCE = dijkstra.cpp

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(EMCC) $(CXXFLAGS) $(WASM_FLAGS) $(SOURCE) -o $(TARGET)

clean:
	rm -f $(TARGET) public/dijkstra.wasm

.PHONY: all clean
