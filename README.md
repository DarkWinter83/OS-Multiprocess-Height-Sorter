
```markdown
# OS Multiprocess Height Sorter

A Windows C++ multiprocessing application using the **Win32 API** (`CreateProcess` and **Shared Memory IPC**) to solve constraint-based height ordering problems in parallel across all available logical CPU cores.

## 📌 Overview
This project was developed for an **Operating Systems** course. Given a list of individuals, a set of heights, and a series of ordering constraints (where person `middle` must have a height strictly between `first` and `last`), the program spawns multiple child processes to search the solution space simultaneously.

- **Parent Process (`parent.cpp`)**: Reads the input file, sets up shared memory segments, spawns one child process per logical processor, manages the execution timer, collects results, and displays an interactive menu.
- **Child Process (`childe.cpp`)**: Reads shared data, repeatedly generates random permutations of heights, counts constraint violations (**paradoxes**), keeps track of its best solution, and writes the result back to shared memory when the timer expires or a `0`-paradox solution is found.

## 📂 Project Structure
```text
├── parent.cpp   # Parent process: IPC setup, process spawning, timer & CLI menu
├── childe.cpp   # Worker process: random permutation search & paradox evaluation
├── test.txt     # Small sample dataset (6 people, 4 constraints)
├── main.txt     # Larger dataset (100 people, 200 constraints)
├── LICENSE
└── README.md

```

## 🧠 Shared Memory Layout (IPC)

The parent and child processes communicate using Win32 named file mappings (`CreateFileMapping` / `OpenFileMapping` / `MapViewOfFile`):

| Mapping Name | Type | Purpose |
| --- | --- | --- |
| `OSpInfo` | `int[4]` | Stores `numNames`, `numConditions`, `logicalProcess`, and `timerFlag` |
| `OSpHeights` | `float[]` | List of available heights |
| `OSpCond` | `int[]` | Flattened constraint triplets (`first`, `middle`, `last`) |
| `OSpRes` | `float[]` | Results buffer (each child writes its best paradox count + height order) |

## ⚙️ Prerequisites

* **OS**: Windows (uses `<Windows.h>` Win32 API)
* **Compiler**: MSVC (Visual Studio) or MinGW-w64 (`g++`)

## 🛠️ Build & Run

### Option 1: Using MinGW (`g++`)

Open a terminal in the project folder and compile both executables:

```bash
g++ -O2 childe.cpp -o childe.exe
g++ -O2 parent.cpp -o parent.exe

```

### Option 2: Using Visual Studio

1. Compile both `childe.cpp` and `parent.cpp` into executables named `childe.exe` and `parent.exe`.
2. Make sure `parent.exe`, `childe.exe`, and the input file (`test.txt` or `main.txt`) are all placed in the **same folder** (or configure the project's Working Directory accordingly).

### Running the Program

Run `parent.exe`:

```bash
./parent.exe

```

1. Enter the execution duration in seconds when prompted.
2. Wait for the parallel search to complete until the countdown finishes.
3. Use the interactive menu to inspect the results:
* `1`: Show the best height ordering found
* `2`: Show full height orderings from all child processes
* `3`: Show the paradox count for each child process
* `0`: Exit



## 📄 Input File Format

```text
<numNames> <numConditions>
<name_1> <name_2> ... <name_N>
<height_1> <height_2> ... <height_N>
<first> <middle> <last>
...

```

Each constraint `<first> <middle> <last>` requires:
`(height[first] < height[middle] < height[last])` **OR** `(height[last] < height[middle] < height[first])`.

> **Note:** By default, `parent.cpp` reads `test.txt`. To use the larger dataset, change `"test.txt"` to `"main.txt"` inside `readMainFile()` and recompile.

## 📜 License

This project is licensed under the MIT License - see the [LICENSE](https://www.google.com/search?q=LICENSE) file for details.

