# Emscripten Setup Guide for Windows

## Issue: SSL Certificate Error

If you're getting SSL certificate errors during installation, here are solutions:

### Solution 1: Update Certificates (Recommended)

1. **Update Python certificates:**
   ```powershell
   python -m pip install --upgrade certifi
   ```

2. **Or set environment variable to skip SSL verification (temporary):**
   ```powershell
   $env:PYTHONHTTPSVERIFY=0
   ```

### Solution 2: Install Without Node.js (Use System Node)

Emscripten can use your system's Node.js instead of downloading it:

1. **Install Node.js separately** (if not already installed):
   - Download from https://nodejs.org/
   - Install Node.js v18 or v20

2. **Install Emscripten without Node.js:**
   ```powershell
   cd emsdk
   .\emsdk install latest --shallow
   ```

### Solution 3: Manual Installation Steps

1. **Install Emscripten SDK components separately:**
   ```powershell
   cd emsdk
   .\emsdk install latest
   ```

   If it fails, try installing components one by one:
   ```powershell
   .\emsdk install 4.0.22
   ```

2. **Activate Emscripten (Windows PowerShell):**
   ```powershell
   .\emsdk activate latest
   .\emsdk_env.bat
   ```

   **OR** add to your PowerShell profile for permanent activation:
   ```powershell
   # Add this to your PowerShell profile
   cd C:\Users\ilias\Documents\ILISI2\ADVANCED_CPP\Path_Finding\emsdk
   .\emsdk activate latest
   .\emsdk_env.bat
   ```

### Solution 4: Use Pre-built Binary (Alternative)

If installation continues to fail, you can:
1. Download pre-built Emscripten from releases
2. Or use Docker with Emscripten pre-installed

## Windows-Specific Commands

**Important:** On Windows PowerShell, use:
- `.\emsdk_env.bat` instead of `source ./emsdk_env.sh`
- `.\emsdk` instead of `./emsdk`

## Verify Installation

After activation, verify it works:
```powershell
emcc --version
```

You should see the Emscripten version.

## Quick Setup Script

Create a file `setup-emsdk.ps1` in the emsdk directory:

```powershell
# setup-emsdk.ps1
.\emsdk install latest
.\emsdk activate latest
.\emsdk_env.bat
emcc --version
```

Then run:
```powershell
.\setup-emsdk.ps1
```
