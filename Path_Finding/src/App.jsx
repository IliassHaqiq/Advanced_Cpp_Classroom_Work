import React, { useState, useEffect, useRef, useCallback } from 'react'
import './App.css'
import PathFindingVisualizer from './components/PathFindingVisualizer'

function App() {
  return (
    <div className="App">
      <header className="App-header">
        <h1>Dijkstra Path Finding Visualizer</h1>
        <p>Click to place obstacles, set start/end points, and visualize the shortest path</p>
      </header>
      <PathFindingVisualizer />
    </div>
  )
}

export default App
