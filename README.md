# Cubic Life
Cubic Life is a powerful cellular automaton engine designed to simulate Conway's Game of Life in 3D dimension.

<img src="assets/demo.gif" alt="image" width="700" height="auto">

## Features
- `OpenCL–OpenGL interop architecture:`Uses OpenCL for GPU-accelerated cellular automaton computation and OpenGL for visualization, with shared GPU buffers that allow both APIs to access the same data without unnecessary CPU readbacks or memory copies.
- `Conway's Game of Life:` CAEngine is specifically designed to run Conway's Game of Life.
- `3D Simulation:` Unlike traditional implementations which are 2D, CAEngine operates in a three-dimensional space.
## Rules
+ A live cell that has live neighbors below 5 or above 6 dies.
+ A dead cell that has 4 live neighbors becomes a live cell.

## Controls
| Key  | Action        |
|------|---------------|
| WASD | Move          |
| RMB  | Enable/Disable Free Look |

## License
This project is licensed under the GPL-2.0 License. See the LICENSE file for details.

