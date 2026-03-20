# Dijkstra Path Finding Visualizer

A WebAssembly-powered path finding visualization tool using Dijkstra's algorithm, built with React and C++.

## Features

- 🚀 **WebAssembly Implementation**: High-performance Dijkstra algorithm written in C++
- 🎨 **Interactive Visualization**: Click and drag to create obstacles, set start/end points
- 📊 **Real-time Path Finding**: Visualize the shortest path between two points
- 🎯 **Modern UI**: Beautiful, responsive React frontend

## Prerequisites

Before you begin, ensure you have the following installed:

1. **Emscripten SDK** (for WebAssembly compilation)
   - Download from: https://emscripten.org/docs/getting_started/downloads.html
   - **Windows Users**: See `SETUP_EMSCRIPTEN.md` for detailed setup instructions
   - Follow installation instructions for your OS
   - Make sure `emcc` is in your PATH
   - **Note**: On Windows, use `.\emsdk_env.bat` instead of `source ./emsdk_env.sh`

2. **Node.js** (v16 or higher)
   - Download from: https://nodejs.org/

3. **npm** or **yarn**

## Installation

1. **Clone or navigate to the project directory**

2. **Install Node.js dependencies:**
   ```bash
   npm install
   ```

3. **Build the WebAssembly module:**
   ```bash
   npm run build:wasm
   ```
   
   This will compile the C++ code to WebAssembly and generate `public/dijkstra.js` and `public/dijkstra.wasm`.

## Running the Application

1. **Start the development server:**
   ```bash
   npm run dev
   ```

2. **Open your browser** and navigate to `http://localhost:3000`

## Usage

1. **Draw Obstacles**: Click the "Draw Obstacles" button, then click or drag on the grid to place obstacles (black cells)

2. **Set Start Point**: Click "Set Start" and click on a cell to set the starting point (green circle with 'S')

3. **Set End Point**: Click "Set End" and click on a cell to set the destination (red circle with 'E')

4. **Find Path**: Click "Find Path" to run Dijkstra's algorithm and visualize the shortest path (green line)

5. **Clear Grid**: Click "Clear Grid" to reset everything

## Project Structure

```
Path_Finding/
├── dijkstra.cpp          # C++ WebAssembly implementation
├── CMakeLists.txt        # CMake build configuration
├── Makefile              # Makefile for building WASM
├── package.json          # Node.js dependencies
├── vite.config.js        # Vite configuration
├── index.html            # HTML entry point
├── public/               # Public assets (WASM files go here)
│   ├── dijkstra.js       # Generated WASM loader
│   └── dijkstra.wasm     # Generated WASM binary
└── src/
    ├── main.jsx          # React entry point
    ├── App.jsx           # Main app component
    ├── App.css           # App styles
    ├── index.css         # Global styles
    └── components/
        ├── PathFindingVisualizer.jsx
        └── PathFindingVisualizer.css
```

## Building for Production

```bash
npm run build
```

This will:
1. Build the WebAssembly module
2. Build the React application for production
3. Output to `dist/` directory

## Algorithm Details

The implementation uses **Dijkstra's algorithm** with the following features:

- **8-directional movement**: Supports horizontal, vertical, and diagonal movement
- **Weighted edges**: Diagonal movement costs more (√2) than straight movement
- **Priority queue**: Uses a min-heap for efficient shortest path calculation
- **Path reconstruction**: Backtracks from end to start using predecessor array

## Troubleshooting

### WebAssembly module not loading
- Ensure `dijkstra.js` and `dijkstra.wasm` are in the `public/` directory
- Check browser console for errors
- Verify Emscripten is properly installed: `emcc --version`

### Build errors
- Make sure Emscripten is activated: `source emsdk_env.sh` (Linux/Mac) or `emsdk_env.bat` (Windows)
- Verify `emcc` is accessible: `which emcc` or `where emcc`

### Path not found
- Ensure start and end points are not on obstacles
- Check that there's a valid path between start and end

## License

MIT
