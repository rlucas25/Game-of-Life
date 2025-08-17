# Conway's Game of Life

C implementation of John Conway's **Game of Life** cellular automaton, developed as a Computational Assignment for the Structured Programming / Programming II course (2025/1).

**Author:** Lucas Rebouças Almeida

---

## Demo

![Conway's Game of Life Demo](demo.gif)

---

## Implemented Rules

At each generation, the state of every cell on the board is updated simultaneously based on its 8 neighbors (horizontal, vertical, and diagonal):

- **Live cell:** represented by `0`
- **Dead cell:** represented by `.`

1. **Birth:** any dead cell with exactly **3** live neighbors becomes a live cell.
2. **Underpopulation:** any live cell with fewer than **2** live neighbors dies.
3. **Overpopulation:** any live cell with more than **3** live neighbors dies.
4. **Survival:** any live cell with **2** or **3** live neighbors remains alive.

---

## Project Structure

- `main.c`: Interactive menu, file reading, board matrix allocation, generation logic, and terminal display or file output.
- `Util.h` / `Util.c`: Helper functions for formatted messages (`error_msg`, `success_msg`) and safe memory allocation (`mallocSafe`).
- `Makefile`: Automates compilation, execution, and binary cleanup.
- `5x5.txt`, `7x7.txt`, `9x9.txt`, `9x15.txt`: Sample files with initial board states.
- `input.txt`: Predefined sequence of menu options for automated execution via input redirection.

---

## How to Compile and Run

### Requirements
- `gcc` compiler
- `make`
- POSIX / Linux environment (due to the use of `unistd.h` / `usleep` and ANSI terminal escape sequences)

### Commands

Compile the project (generates the `GameOfLife.exe` executable):
```bash
make
```

Compile and run:
```bash
make run
```

Or run directly after compiling:
```bash
./GameOfLife.exe
```

To test all sample boards automatically using `input.txt`:
```bash
./GameOfLife.exe < input.txt
```

Clean object files (`.o`) and the executable:
```bash
make clean
```

---

## How to Use

When starting the program, the interactive menu is displayed:

```text
1 - Open input file
2 - Fill input board
3 - Run generations in terminal
4 - Run generations to file
Choose your option (-1 to exit):
```

1. Choose option **`1`** and enter the input file name (e.g., `5x5.txt`).
2. Choose option **`2`** to load the dimensions, number of generations, and initial matrix from the opened file.
3. Choose:
   - **`3`** to watch the animated simulation directly in the terminal (each generation pauses for 700 ms).
   - **`4`** to save all generations to an output file formatted as `<filename>_out.txt` (e.g., `5x5_out.txt`).
4. Enter **`-1`** to exit the program and free allocated memory.

---

## Input File Format

The first line contains three space-separated integers: number of rows, number of columns, and number of generations to simulate. The following lines represent the initial board state using `.` (dead) and `0` (live).

Example (`5x5.txt`):
```text
5 5 3
.....
..0..
...0.
.000.
.....
```
