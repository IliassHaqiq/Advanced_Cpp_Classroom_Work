# Quick Start Guide - Fix Emscripten SSL Error

## Your Current Situation
- ✅ Emscripten SDK cloned
- ❌ SSL certificate error during installation
- ❌ Can't activate Emscripten

## Solution: Install Stable Version (Recommended)

Run these commands in PowerShell:

```powershell
cd C:\Users\ilias\Documents\ILISI2\ADVANCED_CPP\Path_Finding\emsdk
.\emsdk install 3.1.56
.\emsdk activate 3.1.56
.\emsdk_env.bat
emcc --version
```

If `emcc --version` shows the version, you're good to go!

## Complete Setup Steps

### Step 1: Install Emscripten (if not done)
```powershell
cd emsdk
.\emsdk install 3.1.56
.\emsdk activate 3.1.56
```

### Step 2: Activate Emscripten (every time you open a new terminal)
```powershell
cd C:\Users\ilias\Documents\ILISI2\ADVANCED_CPP\Path_Finding\emsdk
.\emsdk_env.bat
```

### Step 3: Go back to project directory
```powershell
cd C:\Users\ilias\Documents\ILISI2\ADVANCED_CPP\Path_Finding
```

### Step 4: Install Node.js dependencies
```powershell
npm install
```

### Step 5: Build WebAssembly module
```powershell
npm run build:wasm
```

This should create `public/dijkstra.js` and `public/dijkstra.wasm`

### Step 6: Run the development server
```powershell
npm run dev
```

### Step 7: Open browser
Navigate to `http://localhost:3000`

## Troubleshooting

### If Step 5 fails (build:wasm)
Make sure Emscripten is activated:
```powershell
cd emsdk
.\emsdk_env.bat
cd ..
npm run build:wasm
```

### If you get "emcc not found"
You need to activate Emscripten first:
```powershell
cd emsdk
.\emsdk_env.bat
```

### Alternative: Use batch file directly
```powershell
.\build-wasm.bat
```

## Important Notes

1. **You must activate Emscripten in each new terminal window:**
   ```powershell
   cd emsdk
   .\emsdk_env.bat
   ```

2. **Or add to PowerShell profile** (one-time setup):
   ```powershell
   notepad $PROFILE
   ```
   Add this line:
   ```powershell
   cd C:\Users\ilias\Documents\ILISI2\ADVANCED_CPP\Path_Finding\emsdk; .\emsdk_env.bat; cd ..
   ```

3. **Windows uses `.bat` files, not `.sh` files:**
   - ✅ `.\emsdk_env.bat`
   - ❌ `source ./emsdk_env.sh`

## Next Steps After Setup

Once everything is working:
1. Draw obstacles on the grid
2. Set start and end points
3. Click "Find Path" to visualize Dijkstra's algorithm
4. Enjoy the visualization! 🎉
