# Cubic Life
A GPU-accelerated 3D Cellular Automaton built with C++, OpenCL, and OpenGL.

Cubic Life explores GPU computing through a three-dimensional implementation of Conway's Game of Life. The simulation runs on the GPU using OpenCL, while OpenGL handles visualization and rendering.

<img src="assets/demo.gif" alt="image" width="700" height="auto">

## Features
- `OpenCL–OpenGL Interoperability:` Shares GPU resources between OpenCL and OpenGL, allowing simulation data to be updated and rendered without unnecessary CPU–GPU transfers.
- `3D Cellular Automaton:` Extends the traditional 2D Game of Life into a three-dimensional grid of cells.
- `GPU-Accelerated Simulation:` Uses OpenCL kernels to calculate cell states and neighboring cells in parallel.
- `Parallel Cell Updates:` Each work-item processes an individual cell, evaluating its neighborhood and determining its next state.
- `3D Visualization:` Renders the cellular automaton using OpenGL.
## Simulation Rules
Each cell can be either alive or dead and interacts with its 26 neighboring cells in a 3D Moore neighborhood.
+ A live cell that has live neighbors below 5 or above 6 dies.
+ A dead cell that has 4 live neighbors becomes a live cell.

The simulation uses two state buffers (current and next) to ensure that all cells are updated simultaneously based on the previous generation.

## Controls
| Key  | Action        |
|------|---------------|
| WASD | Move          |
| RMB  | Enable/Disable Free Look |

## License
This project is licensed under the GPL-2.0 License. See the LICENSE file for details.

