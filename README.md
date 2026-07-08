# Friendship Ring

A rotating circular ring built with **SDL3**.  
Each segment of the ring smoothly changes colour, creating a rainbow effect.

---
![screen_record](assets/ring_demo.gif)

---
## Features

- Continuous rotation of a ring made of 20 connected dots  
- Dynamic colour transitions on the connecting lines  
- Responds to keyboard input  
- Built with SDL3 for cross‑platform compatibility  

---

## Requirements

- **SDL3** development libraries  
- A **C compiler** (GCC, Clang, MSVC)  
- **CMake** (optional – if you want to use the provided build system)  
- **pkg-config** (for automatic dependency detection)

---

## Building

### 1. Install SDL3

**Windows (MSYS2 / UCRT64)**  
```bash
pacman -S mingw-w64-ucrt-x86_64-SDL3
```

**Linux (Debian/Ubuntu)**  
```bash
sudo apt install libsdl3-dev
```

**macOS (Homebrew)**  
```bash
brew install sdl3
```

---

### 2. Compile manually with GCC (using pkg-config)

From the source directory:

```bash
gcc -o friendship_ring ring.c $(pkg-config --cflags --libs sdl3) -lm
```

If `pkg-config` is not available, you can link SDL3 directly (adjust paths to your installation):

```bash
gcc -o friendship_ring ring.c -I/path/to/SDL3/include -L/path/to/SDL3/lib -lSDL3 -lm
```

---

### 3. Build with CMake

#### a) CMakeLists.txt

Place the following `CMakeLists.txt` in the project root:

```cmake
cmake_minimum_required(VERSION 3.10)
project(ring C)

set(CMAKE_C_STANDARD 99)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL3 REQUIRED sdl3)

add_executable(ring ring.c)

target_include_directories(ring PRIVATE ${SDL3_INCLUDE_DIRS})
target_link_libraries(ring ${SDL3_LIBRARIES} m)
```

#### b) Configure and build

Create a build directory and run CMake:

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

This produces the executable `ring` (or `ring.exe` on Windows).

---

### Important notes for MSYS2 UCRT64 users

If you get an error like `Package 'sdl3' not found`, it means `pkg-config` is not looking in the UCRT64 library path. To fix it, set the environment variable **before** running CMake:

```bash
export PKG_CONFIG_PATH=/ucrt64/lib/pkgconfig:$PKG_CONFIG_PATH
cmake -G "MinGW Makefiles" -S . -B build
```

Alternatively, you can use the UCRT64 version of `pkg-config` by ensuring `/ucrt64/bin` comes first in your `PATH`.

---

## Controls

| Key           | Action               |
|---------------|----------------------|
| `ESC`         | Quit the application |
| Window close  | Quit the application |

---

## License

This project is distributed under the **MIT License**. See the [LICENSE](LICENSE) file for details.
