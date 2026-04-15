# Primitive CLI Pixel Engine (Incomplete Snake Project)

This project is an experimental terminal-based "graphical engine" written in C. It was originally intended to be a Snake game but remains in an incomplete, prototype state. It demonstrates an unusual multi-process architecture where one process acts as a renderer and another handles the logic.

## 🏗️ Architecture

The project uses a **dual-process system** communicating via a shared text file (`communication.txt`), effectively using it as a "Video RAM".

- **Renderer (`main.c`)**: Reads from `communication.txt` and renders a 32x32 grid to the terminal using high-density characters (`██`).
- **Logic Engine (`startGame.c`)**: Updates the `communication.txt` file with new pixel data. In its current state, it simply fills the screen with pixels and then clears them.

## ✅ What Works
- **Multi-process IPC**: Uses a text file to synchronize state between two independent processes.
- **Terminal Rendering**: Custom rendering using ANSI escape codes to clear the screen and UTF-8 characters for the grid.
- **Grid Abstraction**: A `board` struct with function pointers for modular operations (Read, Write, Fill, Print).
- **Refresh Rate**: Uses `usleep` to control the frame rate (defined as `REFRESHRATE`).
- **Signal Handling**: Attempts to clean up child processes on `SIGINT` (Ctrl+C).

## ⚠️ What Is Missing / Broken
- **No Game Logic**: Despite being called "snake", there is no snake movement, collision detection, or food mechanics.
- **No User Input**: The logic engine is entirely automated; there is no way to control the output via keyboard.
- **Hardcoded File Paths**: The code incorrectly references `/temp/process_startGame.pid` (most Linux systems use `/tmp`), which will cause a crash or error when trying to stop the game.
- **Performance**: Reading/writing a text file for every "frame" is highly inefficient for a real-time game.
- **Error Handling**: File operations (`fopen`) do not check for null pointers.

## 🚀 How to Run (Development Note)

To compile and run this project, you need to compile both components:

```bash
# Compile the logic engine
gcc startGame.c snake_header.c -o startGame

# Compile the main renderer
gcc main.c snake_header.c -o main

# Run the project
./main
```

*Note: Ensure `communication.txt` exists in the same directory or the program will likely crash on its first read.*

## 📂 Project Structure
- `snake_header.h`: Board definitions and constants (width, height, refresh rate).
- `snake_header.c`: Implementation of the rendering and I/O logic.
- `main.c`: The entry point and terminal renderer.
- `startGame.c`: The automated pixel update logic.
- `communication.txt`: The "shared memory" file.
