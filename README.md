# Spacetime Gravity Simulation

A 3D simulation of gravitational effects and spacetime curvature, made in C++ with OpenGL.

## Building

### Dependencies

- [GLFW](https://www.glfw.org/) - Window and input handling
- [GLAD](https://glad.dav1d.de/) - OpenGL loader
- [GLM](https://github.com/g-truc/glm) - Mathematics library
- [Dear ImGui](https://github.com/ocornut/imgui) - Immediate mode GUI

### Prerequisites
- C++ compiler (makefile uses g++)
- OpenGL 3.3+ compatible GPU
- GLFW3 (windows binaries in dependencies directory)
- GLAD (source code in dependencies directory)
- GLM (header only lib; in dependencies directory)
- Dear ImGui (source code in dependencies directory)

Build using the makefile. The flags in their are for windows only. They won't work on Linux, so you're on your own (you're smart, you can figure it out!).

```bash
# compile Dear ImGui source first in to dependencies/obj/
make imgui

# build
make

# run
./gravity-sim
```

## Project Structure

```
├── src/
│   ├── main.cpp          # Entry point and main loop
│   ├── camera.cpp/h      # Camera controls and movement
│   ├── mesh_gen.cpp      # Mesh generation (spheres, grids)
│   ├── mesh_update.cpp   # Mesh updates and deformation
│   ├── mesh.h            # Mesh data structures
│   ├── shader.cpp/h      # Shader compilation utilities
│   ├── shared.cpp/h      # Shared types and utilities
│   └── shaders/          # GLSL shader files
├── dependencies/         # Third-party libraries
│   ├── imgui/            # Dear ImGui
│   ├── include/          # Header files for GLAD, GLM, and GLFW
│   └── lib/              # Static library file for GLFW and GLAD source file
└── Makefile
```