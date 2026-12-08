# simple-terminal-graphical-engine

A basic terminal-based graphical engine, implementing inter-process communication to update a display board.

## Status

Functional.

## Requirements

- GCC
- POSIX-compliant environment (Linux/Unix recommended)

## Build

```sh
gcc -o main main.c snake_header.c
gcc -o startGame startGame.c snake_header.c
```

## Run

1. Start the main graphical loop:
   ```sh
   ./main
   ```

2. The main program launches `startGame` as a background process, which updates the display board state.

## Layout

- `main.c`: entry point for the display loop
- `startGame.c`: entry point for the process modifying board data
- `snake_header.h`: board structure and function definitions
- `snake_header.c`: board implementation (communication and rendering)
- `communication.txt`: IPC file for board data
