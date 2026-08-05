# 🎮 OpenGL 3.3 Core Profile Breakout Game & Starter Template

A modern, high-performance C++ OpenGL Breakout (Brick Breaker) game built using GLFW, GLAD, and MinGW (GCC) on Windows. This repository serves both as a playable game and a clean starter setup for multi-file C++ OpenGL development in VS Code.

---

## 🚀 Features

- **Modern OpenGL Core Profile (3.3):** Shader-based rendering pipeline utilizing Vertex Buffer Objects (VBOs) and Vertex Array Objects (VAOs).
- **Interactive Gameplay:** Playable paddle, bouncing ball physics, destructible brick grid, and dynamic angle-based ball bounces.
- **VS Code Single-Task System:** Custom `tasks.json` configuration configured to dynamically compile and run any active C++ file with a single keypress (`Ctrl + Shift + B`).

---

## 🛠️ Controls

| Key | Action |
| --- | --- |
| **`A` / `Left Arrow`** | Move Paddle Left |
| **`D` / `Right Arrow`** | Move Paddle Right |
| **`R`** | Restart Game |

---

## 📁 Project Structure

```text
OpenGL_BreakoutGame_Sample/
├── include/          # GLFW and GLAD C++ header files
├── lib/              # GLFW static library (libglfw3.a)
├── src/              # Game source code files
│   ├── breakout.cpp  # Main Breakout game logic & rendering pipeline
│   ├── glad.c        # GLAD OpenGL loader implementation
│   └── main.cpp      # Starter test file
└── README.md         # Documentation
