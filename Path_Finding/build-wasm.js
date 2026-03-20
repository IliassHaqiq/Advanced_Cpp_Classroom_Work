// Cross-platform WebAssembly build script
const { execSync } = require('child_process');
const os = require('os');
const path = require('path');

const platform = os.platform();
const isWindows = platform === 'win32';

console.log('Building WebAssembly module...');

const emccCommand = `emcc -O3 -std=c++17 -s WASM=1 -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap","UTF8ToString","_malloc","_free"]' -s ALLOW_MEMORY_GROWTH=1 -s MODULARIZE=1 -s EXPORT_NAME='createModule' --bind dijkstra.cpp -o public/dijkstra.js`;

try {
  execSync(emccCommand, { stdio: 'inherit', shell: isWindows });
  console.log('\n✅ Build successful! Files created in public/');
} catch (error) {
  console.error('\n❌ Build failed!');
  console.error('Make sure Emscripten is installed and emcc is in your PATH.');
  console.error('Run: emsdk_env.bat (Windows) or source emsdk_env.sh (Linux/Mac)');
  process.exit(1);
}
