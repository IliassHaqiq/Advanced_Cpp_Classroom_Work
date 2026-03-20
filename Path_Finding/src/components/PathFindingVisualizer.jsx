import React, { useState, useEffect, useRef, useCallback } from 'react'
import './PathFindingVisualizer.css'

const GRID_SIZE = 30
const CELL_SIZE = 20

const PathFindingVisualizer = () => {
  const [grid, setGrid] = useState([])
  const [start, setStart] = useState({ x: 5, y: 5 })
  const [end, setEnd] = useState({ x: 24, y: 24 })
  const [path, setPath] = useState([])
  const [isDrawing, setIsDrawing] = useState(false)
  const [drawMode, setDrawMode] = useState('obstacle') // 'obstacle', 'start', 'end'
  const [wasmModule, setWasmModule] = useState(null)
  const [isLoading, setIsLoading] = useState(true)
  const canvasRef = useRef(null)

  // Initialize WebAssembly module
  useEffect(() => {
    const loadWasm = async () => {
      try {
        // Load WebAssembly module from public directory
        const wasmModule = await import('/dijkstra.js')
        const wasm = await wasmModule.default()
        setWasmModule(wasm)
        setIsLoading(false)
        
        // Initialize grid in WebAssembly
        wasm.ccall('init_grid', null, ['number', 'number'], [GRID_SIZE, GRID_SIZE])
      } catch (error) {
        console.error('Failed to load WebAssembly module:', error)
        console.error('Make sure to build the WASM module first: npm run build:wasm')
        setIsLoading(false)
      }
    }
    
    loadWasm()
  }, [])

  // Initialize grid
  useEffect(() => {
    const newGrid = Array(GRID_SIZE).fill(null).map(() => 
      Array(GRID_SIZE).fill(0)
    )
    setGrid(newGrid)
  }, [])

  // Update WebAssembly grid when React grid changes
  useEffect(() => {
    if (!wasmModule) return
    
    for (let y = 0; y < GRID_SIZE; y++) {
      for (let x = 0; x < GRID_SIZE; x++) {
        wasmModule.ccall('set_cell', null, ['number', 'number', 'number'], [x, y, grid[y][x]])
      }
    }
  }, [grid, wasmModule])

  // Find path using WebAssembly
  const findPath = useCallback(() => {
    if (!wasmModule) {
      console.error('WebAssembly module not loaded')
      return
    }

    try {
      const pathPtr = wasmModule.ccall(
        'find_path',
        'number',
        ['number', 'number', 'number', 'number'],
        [start.x, start.y, end.x, end.y]
      )

      if (!pathPtr) {
        setPath([])
        return
      }

      const pathLength = wasmModule.HEAP32[pathPtr / 4]
      const pathArray = []
      
      for (let i = 0; i < pathLength; i++) {
        const x = wasmModule.HEAP32[(pathPtr / 4) + 1 + i * 2]
        const y = wasmModule.HEAP32[(pathPtr / 4) + 2 + i * 2]
        pathArray.push({ x, y })
      }

      wasmModule.ccall('free_path', null, ['number'], [pathPtr])
      setPath(pathArray)
    } catch (error) {
      console.error('Error finding path:', error)
      setPath([])
    }
  }, [wasmModule, start, end])

  // Handle canvas click
  const handleCanvasClick = (e) => {
    const canvas = canvasRef.current
    const rect = canvas.getBoundingClientRect()
    const x = Math.floor((e.clientX - rect.left) / CELL_SIZE)
    const y = Math.floor((e.clientY - rect.top) / CELL_SIZE)

    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) return

    if (drawMode === 'start') {
      setStart({ x, y })
    } else if (drawMode === 'end') {
      setEnd({ x, y })
    } else if (drawMode === 'obstacle') {
      const newGrid = grid.map(row => [...row])
      newGrid[y][x] = newGrid[y][x] === 0 ? 1 : 0
      setGrid(newGrid)
    }
    
    setPath([])
  }

  // Handle mouse down
  const handleMouseDown = (e) => {
    setIsDrawing(true)
    handleCanvasClick(e)
  }

  // Handle mouse move (for drawing obstacles)
  const handleMouseMove = (e) => {
    if (!isDrawing || drawMode !== 'obstacle') return
    
    const canvas = canvasRef.current
    const rect = canvas.getBoundingClientRect()
    const x = Math.floor((e.clientX - rect.left) / CELL_SIZE)
    const y = Math.floor((e.clientY - rect.top) / CELL_SIZE)

    if (x < 0 || x >= GRID_SIZE || y < 0 || y >= GRID_SIZE) return

    const newGrid = grid.map(row => [...row])
    if (newGrid[y][x] === 0) {
      newGrid[y][x] = 1
      setGrid(newGrid)
    }
  }

  // Handle mouse up
  const handleMouseUp = () => {
    setIsDrawing(false)
  }

  // Draw on canvas
  useEffect(() => {
    const canvas = canvasRef.current
    if (!canvas) return

    const ctx = canvas.getContext('2d')
    ctx.clearRect(0, 0, canvas.width, canvas.height)

    // Draw grid
    for (let y = 0; y < GRID_SIZE; y++) {
      for (let x = 0; x < GRID_SIZE; x++) {
        const cellX = x * CELL_SIZE
        const cellY = y * CELL_SIZE

        // Draw cell background
        if (grid[y][x] === 1) {
          ctx.fillStyle = '#2d3748'
          ctx.fillRect(cellX, cellY, CELL_SIZE, CELL_SIZE)
        } else {
          ctx.fillStyle = '#f7fafc'
          ctx.fillRect(cellX, cellY, CELL_SIZE, CELL_SIZE)
        }

        // Draw grid lines
        ctx.strokeStyle = '#cbd5e0'
        ctx.lineWidth = 1
        ctx.strokeRect(cellX, cellY, CELL_SIZE, CELL_SIZE)
      }
    }

    // Draw path
    if (path.length > 0) {
      ctx.strokeStyle = '#48bb78'
      ctx.lineWidth = 3
      ctx.beginPath()
      path.forEach((point, index) => {
        const x = point.x * CELL_SIZE + CELL_SIZE / 2
        const y = point.y * CELL_SIZE + CELL_SIZE / 2
        if (index === 0) {
          ctx.moveTo(x, y)
        } else {
          ctx.lineTo(x, y)
        }
      })
      ctx.stroke()

      // Draw path nodes
      path.forEach((point) => {
        ctx.fillStyle = '#48bb78'
        ctx.beginPath()
        ctx.arc(
          point.x * CELL_SIZE + CELL_SIZE / 2,
          point.y * CELL_SIZE + CELL_SIZE / 2,
          4,
          0,
          2 * Math.PI
        )
        ctx.fill()
      })
    }

    // Draw start point
    ctx.fillStyle = '#48bb78'
    ctx.beginPath()
    ctx.arc(
      start.x * CELL_SIZE + CELL_SIZE / 2,
      start.y * CELL_SIZE + CELL_SIZE / 2,
      CELL_SIZE / 2 - 2,
      0,
      2 * Math.PI
    )
    ctx.fill()
    ctx.fillStyle = 'white'
    ctx.font = 'bold 12px Arial'
    ctx.textAlign = 'center'
    ctx.textBaseline = 'middle'
    ctx.fillText('S', start.x * CELL_SIZE + CELL_SIZE / 2, start.y * CELL_SIZE + CELL_SIZE / 2)

    // Draw end point
    ctx.fillStyle = '#f56565'
    ctx.beginPath()
    ctx.arc(
      end.x * CELL_SIZE + CELL_SIZE / 2,
      end.y * CELL_SIZE + CELL_SIZE / 2,
      CELL_SIZE / 2 - 2,
      0,
      2 * Math.PI
    )
    ctx.fill()
    ctx.fillStyle = 'white'
    ctx.fillText('E', end.x * CELL_SIZE + CELL_SIZE / 2, end.y * CELL_SIZE + CELL_SIZE / 2)
  }, [grid, path, start, end])

  if (isLoading) {
    return (
      <div className="loading">
        <p>Loading WebAssembly module...</p>
      </div>
    )
  }

  return (
    <div className="visualizer-container">
      <div className="controls">
        <button
          className={`control-btn ${drawMode === 'obstacle' ? 'active' : ''}`}
          onClick={() => setDrawMode('obstacle')}
        >
          Draw Obstacles
        </button>
        <button
          className={`control-btn ${drawMode === 'start' ? 'active' : ''}`}
          onClick={() => setDrawMode('start')}
        >
          Set Start
        </button>
        <button
          className={`control-btn ${drawMode === 'end' ? 'active' : ''}`}
          onClick={() => setDrawMode('end')}
        >
          Set End
        </button>
        <button className="control-btn find-path-btn" onClick={findPath}>
          Find Path
        </button>
        <button
          className="control-btn"
          onClick={() => {
            setGrid(Array(GRID_SIZE).fill(null).map(() => Array(GRID_SIZE).fill(0)))
            setPath([])
          }}
        >
          Clear Grid
        </button>
      </div>
      <div className="canvas-container">
        <canvas
          ref={canvasRef}
          width={GRID_SIZE * CELL_SIZE}
          height={GRID_SIZE * CELL_SIZE}
          onClick={handleCanvasClick}
          onMouseDown={handleMouseDown}
          onMouseMove={handleMouseMove}
          onMouseUp={handleMouseUp}
          onMouseLeave={handleMouseUp}
          className="path-canvas"
        />
      </div>
      {path.length > 0 && (
        <div className="path-info">
          <p>Path found! Length: {path.length} cells</p>
        </div>
      )}
    </div>
  )
}

export default PathFindingVisualizer
