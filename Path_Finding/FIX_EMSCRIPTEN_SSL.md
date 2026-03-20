# Fix Emscripten SSL Certificate Error on Windows

## Quick Solutions (Try in Order)

### Solution 1: Install Older Stable Version (Easiest)

The SSL error often occurs with the latest version. Try installing an older, more stable version:

```powershell
cd emsdk
.\emsdk install 3.1.56
.\emsdk activate 3.1.56
.\emsdk_env.bat
```

### Solution 2: Install Without Node.js (Use System Node)

If you already have Node.js installed, you can skip the Node.js download:

1. **First, verify Node.js is installed:**
   ```powershell
   node --version
   ```

2. **If Node.js is installed, modify the installation:**
   ```powershell
   cd emsdk
   # Install without Node.js component
   .\emsdk install latest --shallow
   ```

### Solution 3: Set SSL Verification to Off (Temporary)

**Warning:** Only use this if other methods fail. This disables SSL verification temporarily.

```powershell
cd emsdk
$env:PYTHONHTTPSVERIFY=0
.\emsdk install latest
.\emsdk activate latest
.\emsdk_env.bat
```

### Solution 4: Manual Component Installation

Install components one by one to identify which one fails:

```powershell
cd emsdk
.\emsdk install node-18.20.4-64bit
.\emsdk install python-3.11.4-64bit
.\emsdk install emscripten-3.1.56
.\emsdk activate emscripten-3.1.56
.\emsdk_env.bat
```

### Solution 5: Use Pre-installed Python/Node

If you have Python and Node.js already installed system-wide:

1. **Verify installations:**
   ```powershell
   python --version
   node --version
   ```

2. **Install Emscripten only:**
   ```powershell
   cd emsdk
   .\emsdk install emscripten-3.1.56
   .\emsdk activate emscripten-3.1.56
   .\emsdk_env.bat
   ```

## Recommended Approach

**I recommend Solution 1** - installing version 3.1.56, which is stable and well-tested:

```powershell
cd C:\Users\ilias\Documents\ILISI2\ADVANCED_CPP\Path_Finding\emsdk
.\emsdk install 3.1.56
.\emsdk activate 3.1.56
.\emsdk_env.bat
emcc --version
```

## After Successful Installation

Once Emscripten is installed, you need to activate it each time you open a new terminal:

```powershell
cd C:\Users\ilias\Documents\ILISI2\ADVANCED_CPP\Path_Finding\emsdk
.\emsdk_env.bat
```

Or add this to your PowerShell profile for automatic activation:
```powershell
notepad $PROFILE
```

Then add:
```powershell
cd C:\Users\ilias\Documents\ILISI2\ADVANCED_CPP\Path_Finding\emsdk
.\emsdk_env.bat
cd C:\Users\ilias\Documents\ILISI2\ADVANCED_CPP\Path_Finding
```

## Verify Installation

After activation, verify it works:
```powershell
emcc --version
```

You should see output like:
```
emcc (Emscripten gcc/clang-like replacement + linker emulating GNU ld) 3.1.56
```

## Next Steps

Once Emscripten is working:
1. Navigate back to project root: `cd ..`
2. Build WebAssembly: `npm run build:wasm`
3. Run dev server: `npm run dev`
