# 🔬 Physics Lab

**A real-time physics simulation built with C and Raylib.**

Physics Lab is an interactive project developed in C using the Raylib graphics library. It simulates the motion of a ball under gravity, with adjustable physical parameters and real-time visualization of velocity and mechanical energy.

The project was created as a practical way to study programming, physics, mathematics, and computer graphics.

## ✨ Features

- Real-time 2D physics simulation.
- Gravity adjustment.
- Elasticity control for ground collisions.
- Horizontal movement and friction.
- Real-time velocity vector visualization.
- Kinetic, potential, and mechanical energy calculations.
- Interactive keyboard controls.
- Simulation reset.

## 🛠️ Technologies

- **C** — core programming language.
- **Raylib** — graphics, window management, and input handling.
- **Clang** — compilation.

## 🎮 Controls

| Key | Action |
|---|---|
| ↑ / ↓ | Increase / decrease gravity |
| ← / → | Move the ball horizontally |
| E / Q | Increase / decrease elasticity |
| T / G | Increase / decrease friction |
| R | Reset simulation |

## 🚀 Getting Started

### Requirements

- macOS
- Xcode Command Line Tools
- Homebrew
- Raylib

### Install Raylib

```bash
brew install raylib
```

### Clone the repository

```bash
git clone https://github.com/JoniLavorat/PshysicsLab./
cd PshysicsLab.
```

### Compile

```bash
clang main.c -o physics \
-I/opt/homebrew/opt/raylib/include \
-L/opt/homebrew/opt/raylib/lib \
-lraylib \
-framework CoreVideo \
-framework IOKit \
-framework Cocoa \
-framework GLUT \
-framework OpenGL
```

### Run

```bash
./physics
```

## 📐 Physics Concepts

The simulation explores concepts such as:

- Acceleration due to gravity.
- Velocity and displacement.
- Elastic collisions.
- Friction and horizontal motion.
- Kinetic energy.
- Gravitational potential energy.
- Mechanical energy.

**Note:** The current simulation uses pixels as its distance unit. Energy values are therefore illustrative and are not expressed in joules.

## 🗺️ Future Improvements

- [ ] Multiple objects with different physical properties.
- [ ] Trajectory visualization.
- [ ] Acceleration vector.
- [ ] Real-time energy graphs.
- [ ] Improved collision and friction models.
- [ ] Refactoring into modular functions.
- [ ] More interactive simulation controls.

## 👨‍💻 Author

**Walter J. A. Lavorat**

- GitHub: [@JoniLavorat](https://github.com/JoniLavorat)
- LinkedIn: [Walter Lavorat](https://www.linkedin.com/in/walter-lavorat/)

---

*Built with C, curiosity, and a passion for understanding how things work.*
