# PowerShell script to setup Emscripten on Windows
# Run this from the emsdk directory

Write-Host "Installing Emscripten SDK..." -ForegroundColor Green

# Try to install latest
Write-Host "Attempting to install latest Emscripten..." -ForegroundColor Yellow
.\emsdk install latest

if ($LASTEXITCODE -ne 0) {
    Write-Host "Installation failed. Trying alternative method..." -ForegroundColor Yellow
    
    # Try installing specific version
    Write-Host "Installing version 3.1.56 (more stable)..." -ForegroundColor Yellow
    .\emsdk install 3.1.56
    .\emsdk activate 3.1.56
} else {
    Write-Host "Activating Emscripten..." -ForegroundColor Yellow
    .\emsdk activate latest
}

Write-Host "Setting up environment..." -ForegroundColor Yellow
.\emsdk_env.bat

Write-Host "Verifying installation..." -ForegroundColor Yellow
emcc --version

if ($LASTEXITCODE -eq 0) {
    Write-Host "Emscripten installed successfully!" -ForegroundColor Green
    Write-Host "You can now run: npm run build:wasm" -ForegroundColor Green
} else {
    Write-Host "Installation verification failed. Please check the errors above." -ForegroundColor Red
}
