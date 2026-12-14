# CanEngine

**A modular 3D rendering engine built with modern C++ and OpenGL.**

CanEngine is a personal game engine development project created as part of my Computer Engineering studies. The project focuses on understanding and implementing the fundamental systems behind a real-time 3D engine, with an emphasis on modular architecture, graphics programming, and modern C++.

The first milestone, **v0.1.0**, establishes the engine's core architecture and a working 3D rendering pipeline.

---

## Demo

<p align="center">
  <img src="assets/screenshots/canengine-demo.png" alt="CanEngine 3D Demo" width="800">
</p>

*CanEngine rendering a textured 3D cube with multiple textures and real-time camera controls.*

---

## Features

### Engine Core
- Modular Engine / Sandbox architecture
- Application lifecycle management
- Main game loop
- Delta-time based updates
- Logging system

### Window & Input
- GLFW-based window management
- Keyboard and mouse input handling
- Window resize callbacks
- Key state and just-pressed input queries
- Mouse position and button state queries

### Graphics & Rendering
- OpenGL 3.3 Core rendering
- GLAD-based OpenGL function loading
- Vertex Array Objects (VAO)
- Vertex Buffer Objects (VBO)
- Index Buffer Objects (EBO)
- Shader compilation and linking
- GLSL shader management
- Uniform management
- RGB and RGBA texture support
- Multiple texture sampling
- Alpha blending

### Mathematics & Scene
- GLM integration
- Position, rotation, and scale transformations
- Model matrix generation
- View and perspective projection matrices
- Camera movement and rotation
- Delta-time based camera movement

### Performance Monitoring
- FPS measurement
- Frame time measurement

---

## Technology Stack

| Technology | Purpose |
|---|---|
| C++20 | Core programming language |
| CMake | Build system |
| OpenGL 3.3 Core | Graphics API |
| GLFW | Window and input management |
| GLAD | OpenGL function loading |
| GLM | Mathematics and transformations |
| stb_image | Image loading |
| GLSL | GPU shader programming |

---

## Architecture

CanEngine separates the engine's core responsibilities from the application that uses it.

The current high-level structure is:

```text
             Sandbox
                |
                v
            Application
                |
                v
              Engine
                |
                v
             Renderer
                |
                v
              Shader
```

The engine is built as a static library, while the Sandbox is a separate executable that demonstrates its functionality.

Core responsibilities are separated into dedicated components:

- **Application:** Manages application startup, execution, and shutdown.
- **Engine:** Handles engine initialization, the main loop, window integration, and performance monitoring.
- **Window:** Manages the GLFW window and window events.
- **Input:** Provides keyboard and mouse input queries.
- **Renderer:** Manages rendering resources and submits geometry for rendering.
- **Shader:** Handles GLSL shader compilation, linking, and uniforms.
- **Texture:** Manages OpenGL texture resources.
- **Camera:** Calculates view and projection matrices and handles camera movement.
- **Transform:** Represents an object's position, rotation, and scale.
- **PerformanceMonitor:** Measures FPS and frame time.

The Sandbox application is responsible for creating and providing the assets and scene objects used by the engine.

---

## Project Structure

```text
CanEngine/
│
├── engine/
│   ├── include/
│   │   └── CanEngine/
│   ├── src/
│   ├── third_party/
│   │
│   └── CMakeLists.txt
│
├── sandbox/
│   ├── src/
│   └── CMakeLists.txt
│
├── assets/
│   ├── images/
│   └── shaders/
│
├── docs/
│   └── CANENGINE_V0.1_PLAN.md
│
├── CMakeLists.txt
└── README.md
```

---

## Controls

The Sandbox currently provides the following controls:

| Key | Action |
|---|---|
| W | Move camera forward |
| A | Move camera left |
| S | Move camera backward |
| D | Move camera right |
| Arrow Up | Rotate camera upward |
| Arrow Down | Rotate camera downward |
| Arrow Left | Rotate camera left |
| Arrow Right | Rotate camera right |

Camera movement is calculated using delta time to maintain consistent movement speed across different frame rates.

---

## Build Instructions

### Requirements

- A C++20 compatible compiler
- CMake 3.20 or newer
- GLFW 3.5
- GLM
- A graphics driver supporting OpenGL 3.3 Core

GLAD and stb_image are included in the repository.

### Build

Clone the repository:

```bash
git clone https://github.com/cangulcan5454/CanEngine.git
cd CanEngine
```

Configure the project:

```bash
cmake -S . -B build
```

Build:

```bash
cmake --build build --config Release
```

### Run

After building, run the generated `Sandbox` executable.

The build process automatically copies the assets directory next to the executable.

Run the executable from its output directory so that relative asset paths can be resolved correctly.

---

## Current Status

**Latest Release: v0.1.0**

The first development milestone is complete.

The current version provides:
- A modular engine and application structure.
- Window and input management.
- A working OpenGL rendering pipeline.
- Shader and texture management.
- 3D transformations and camera controls.
- A demonstration scene.
- FPS and frame time monitoring.

For the detailed development scope and completed milestones, see [the v0.1 development plan](docs/CANENGINE_V0.1_PLAN.md).

---

## Future Development

Possible areas of future development include:

- Improved resource management
- More flexible rendering and scene systems
- Expanded graphics capabilities
- Additional engine architecture improvements

These are potential future directions and are not part of the current v0.1.0 release.

---

## License

This project is currently maintained as a personal educational and engineering project.