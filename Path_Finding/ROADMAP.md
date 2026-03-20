# Project Roadmap: Dijkstra Path Finding with WebAssembly

## Overview
This project implements Dijkstra's shortest path algorithm using WebAssembly (C++) with a React frontend for visualization.

## Project Structure

### Phase 1: WebAssembly Implementation ✅
- [x] **dijkstra.cpp**: Core C++ implementation of Dijkstra's algorithm
  - Grid initialization
  - Obstacle management
  - Path finding with 8-directional movement
  - Path reconstruction
  - Memory management for path results

### Phase 2: Build System ✅
- [x] **Makefile**: Simple build configuration for Emscripten
- [x] **CMakeLists.txt**: Alternative CMake build (optional)
- [x] Build script integration in package.json

### Phase 3: React Frontend ✅
- [x] **React Application Setup**
  - Vite configuration
  - Component structure
  - State management

- [x] **PathFindingVisualizer Component**
  - Interactive grid canvas
  - Click/drag obstacle drawing
  - Start/end point placement
  - Real-time path visualization
  - Control panel UI

### Phase 4: Integration ✅
- [x] WebAssembly module loading
- [x] Grid synchronization between React and WASM
- [x] Path finding function calls
- [x] Result visualization

## Getting Started

### Step 1: Install Prerequisites
1. **Emscripten SDK**
   ```bash
   # Download and install from https://emscripten.org
   # Activate: source emsdk_env.sh (Linux/Mac) or emsdk_env.bat (Windows)
   ```

2. **Node.js and npm**
   - Install Node.js v16+ from nodejs.org

### Step 2: Install Dependencies
```bash
npm install
```

### Step 3: Build WebAssembly Module
```bash
npm run build:wasm
```
This compiles `dijkstra.cpp` to `public/dijkstra.js` and `public/dijkstra.wasm`

### Step 4: Run Development Server
```bash
npm run dev
```

### Step 5: Open Browser
Navigate to `http://localhost:3000`

## Algorithm Details

### Dijkstra's Algorithm Implementation
- **Data Structure**: Priority queue (min-heap) for efficient node selection
- **Movement**: 8-directional (N, S, E, W, NE, NW, SE, SW)
- **Costs**: 
  - Straight movement: 1 unit
  - Diagonal movement: √2 units (scaled to 14 for integer math)
- **Features**:
  - Obstacle avoidance
  - Shortest path guarantee
  - Path reconstruction via predecessor array

### WebAssembly Interface
Exported functions:
- `init_grid(width, height)`: Initialize grid
- `set_cell(x, y, value)`: Set cell state (0=walkable, 1=obstacle)
- `get_cell(x, y)`: Get cell state
- `find_path(start_x, start_y, end_x, end_y)`: Find shortest path
- `free_path(path_ptr)`: Free allocated path memory
- `get_distance(x, y)`: Get distance from start to cell

## File Descriptions

### Core Files
- **dijkstra.cpp**: WebAssembly C++ implementation
- **Makefile**: Build configuration for Emscripten
- **CMakeLists.txt**: Alternative CMake build config

### Frontend Files
- **src/App.jsx**: Main application component
- **src/components/PathFindingVisualizer.jsx**: Core visualization component
- **src/components/PathFindingVisualizer.css**: Component styles
- **vite.config.js**: Vite bundler configuration

### Configuration
- **package.json**: Dependencies and scripts
- **index.html**: HTML entry point
- **README.md**: Detailed documentation

## Usage Workflow

1. **Draw Obstacles**: Select "Draw Obstacles" mode, click/drag on grid
2. **Set Start**: Select "Set Start", click on grid cell
3. **Set End**: Select "Set End", click on grid cell
4. **Find Path**: Click "Find Path" button
5. **Visualize**: Green line shows shortest path
6. **Clear**: Reset grid with "Clear Grid"

## Next Steps (Optional Enhancements)

### Potential Improvements
- [ ] Add A* algorithm option (heuristic-based)
- [ ] Animate path finding process (step-by-step visualization)
- [ ] Add different terrain types with varying costs
- [ ] Export/import grid configurations
- [ ] Performance metrics display
- [ ] Mobile touch support
- [ ] Grid size customization
- [ ] Multiple algorithm comparison

### Performance Optimizations
- [ ] Pre-allocate memory pools
- [ ] Optimize grid updates (batch operations)
- [ ] Web Workers for path finding
- [ ] Canvas optimization (requestAnimationFrame)

## Troubleshooting

### Common Issues

1. **WASM not loading**
   - Ensure `npm run build:wasm` completed successfully
   - Check browser console for errors
   - Verify files exist in `public/` directory

2. **Build errors**
   - Verify Emscripten is installed and activated
   - Check `emcc --version` works
   - Ensure C++ compiler is available

3. **Path not found**
   - Check start/end are not on obstacles
   - Verify there's a valid path between points
   - Try clearing and redrawing obstacles

## Technology Stack

- **Backend**: C++ (WebAssembly via Emscripten)
- **Frontend**: React 18, Vite
- **Visualization**: HTML5 Canvas
- **Build Tools**: Emscripten, npm, Vite

## License
MIT
