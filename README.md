# OpenGL Rasterization Lab

[![Graphics checks](https://github.com/Musfiq53062/OpenGL-Rasterization-Lab/actions/workflows/ci.yml/badge.svg)](https://github.com/Musfiq53062/OpenGL-Rasterization-Lab/actions/workflows/ci.yml)

A modernized educational **C++17 / OpenGL / FreeGLUT** project based on three computer graphics coursework concepts: Digital Differential Analyzer (DDA), midpoint/Bresenham line rasterization, and 2D house geometry.

[**Open the interactive live demo ↗**](https://musfiq53062.github.io/OpenGL-Rasterization-Lab/) · [Native source](src/main.cpp)

The browser companion provides editable coordinates, selectable line modes, presets, animation, pixel-count comparison and a 2D house scene using Canvas. It is independent of native FreeGLUT, with tests comparing its pixel arrays exactly against the compiled C++ core.

## Features

- Deterministic DDA via exact rational sampling instead of dividing by slope.
- Generalized midpoint/Bresenham decision rule covering all eight octants.
- Vertical, horizontal, negative-slope, reversed and zero-length line segments.
- Interactive OpenGL grid with selectable endpoints, DDA/midpoint comparison, and a polygon-based 2D house scene.
- Aspect-ratio-preserving square viewport and keyboard/mouse controls.
- GPU-independent core, exhaustive geometric invariant tests, sanitizers and actual framebuffer smoke tests in CI.

## Build and run

Requires GCC or Clang with C++17 and GNU Make; the desktop renderer additionally needs OpenGL compatibility support and FreeGLUT.

On Debian/Ubuntu:

```sh
sudo apt-get install g++ make freeglut3-dev libgl1-mesa-dev libglu1-mesa-dev
git clone https://github.com/Musfiq53062/OpenGL-Rasterization-Lab.git
cd OpenGL-Rasterization-Lab
make test
make app
./build/raster_lab
```

On Windows, use a C++17 compiler and FreeGLUT development libraries (for example MSYS2/MinGW), with the equivalent compiler and linker flags. The rasterization core does not depend on Windows headers or a specific IDE.

### Controls

| Input | Action |
|---|---|
| Left mouse click | Alternate start and finish grid coordinates |
| D | Digital Differential Analyzer |
| M | Midpoint / Bresenham |
| C | Compare both algorithms (teal DDA, orange midpoint, pale shared pixels) |
| H | 2D house scene |
| R | Reset endpoints |
| Esc / Q | Exit |

### Verification

```sh
make test
make sanitize
make web-test  # requires Node.js 22+; compares JS and native C++ arrays
# Linux headless OpenGL test (install xvfb and xauth first)
make smoke
```

The algorithm tests cover 28,561 endpoint pairs per algorithm, plus signed extremes and projection checks. They verify the endpoints, number of pixels, bounding box, unique and connected pixels, half-pixel accuracy and exact reversal symmetry. CI runs GCC and Clang normal/sanitizer builds and checks native OpenGL framebuffer output.

## Architecture

```text
include/raster.hpp       Pure algorithms and viewport mapping
src/main.cpp             FreeGLUT desktop visualization
tests/raster_tests.cpp   Exhaustive geometric invariants
tests/frame_check.py     Actual OpenGL framebuffer checks
docs/                    Coursework remediation and limitations
```

For a segment with N = max(|dx|, |dy|), both algorithms use O(N) time and return O(N) pixels. The rendering uses the OpenGL compatibility API for educational continuity, not a modern shader pipeline. Half-pixel ties can differ between the two algorithms.

See [coursework review](docs/COURSEWORK_REVIEW.md) for implementation improvements. Original course files, private identifiers and assessment documents are excluded.

**Maintained by Md. Musfiqur Rahman** · [Portfolio](https://musfiq53062.github.io/Portfolio/)
