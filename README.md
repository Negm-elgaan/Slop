# Slop

Slop is a lightweight C++ build system that performs fast incremental builds with minimal configuration.

Instead of recompiling an entire project every time, Slop:

* Compiles only source files that have changed.
* Detects header file changes using automatically generated dependency files (`.d`).
* Recompiles only affected source files.
* Relinks the executable only when necessary.
* Automatically discovers `.cpp` files when no `build.txt` is present.
* Searches subdirectories recursively in automatic mode.
* Supports custom compilers.
* Supports custom compiler and linker flags.

No Makefiles or CMake are required.

---

# Requirements

* FreeBSD or Linux
* A C++17 compatible compiler
* Clang++ (default) or any compatible compiler such as GCC

---

# Installation

Compile Slop:

```sh
clang++ mains.cpp Slop.cpp -o Slop
```

(Optional) Install it system-wide:

```sh
cp Slop /usr/local/bin/slop
chmod +x /usr/local/bin/slop
```

You can now run Slop from any directory:

```sh
slop
```

If you prefer the original name:

```sh
cp Slop /usr/local/bin/Slop
chmod +x /usr/local/bin/Slop
```

Run it using:

```sh
Slop
```

To verify the installed executable:

```sh
which slop
```

or

```sh
which Slop
```

---

# Getting Started

Slop supports two build modes.

---

# Automatic Mode (No build.txt)

If no `build.txt` exists in the current directory, Slop automatically:

* Searches the current directory and all subdirectories for `.cpp` files.
* Compiles every discovered source file.
* Generates dependency (`.d`) files automatically.
* Performs incremental compilation.
* Links only when necessary.
* Uses the current directory name as the executable name.

Example:

```text
PhysicsEngine/
│
├── main.cpp
├── Engine.cpp
├── Engine.h
│
├── Math/
│   ├── Matrix.cpp
│   └── Matrix.h
│
└── Renderer/
    ├── Renderer.cpp
    └── Renderer.h
```

Running

```sh
slop
```

produces

```text
PhysicsEngine
```

No configuration file is required.

---

# Configured Mode (build.txt)

If a file named `build.txt` exists, Slop uses it instead of automatic discovery.

Example:

```text
Game/
│
├── build.txt
├── main.cpp
├── Player.cpp
├── Player.h
├── Math.cpp
└── Math.h
```

Run:

```sh
slop
```

or

```sh
Slop
```

---

# build.txt Format

Slop currently supports four configuration options.

Example:

```text
source=main.cpp Player.cpp Math.cpp

output=Game

compiler=clang++

flags=-std=c++20 -O2
```

Only `source=` and `output=` are required.

`compiler=` and `flags=` are optional.

---

## source=

Lists every source file belonging to the project.

Example:

```text
source=main.cpp
```

Multiple files:

```text
source=main.cpp Player.cpp Renderer.cpp Window.cpp
```

Only `.cpp` files should be listed.

Do **not** include header files.

Correct:

```text
source=main.cpp Math.cpp
```

Incorrect:

```text
source=main.cpp Math.h
```

---

## output=

Specifies the executable name.

Example:

```text
output=Calculator
```

---

## compiler= (Optional)

Specifies which compiler Slop should invoke.

Examples:

```text
compiler=clang++
```

```text
compiler=g++
```

If omitted, Slop uses:

```text
clang++
```

---

## flags= (Optional)

Specifies additional compiler and linker flags.

Examples:

```text
flags=-std=c++20 -O3
```

Enable warnings:

```text
flags=-Wall -Wextra
```

Specify include directories:

```text
flags=-Iinclude
```

Link libraries:

```text
flags=-L/usr/local/lib -lboost_system
```

OpenCV example:

```text
flags=-I/usr/local/include/opencv4 -L/usr/local/lib -lopencv_core -lopencv_imgproc -lopencv_highgui
```

Flags are applied during both compilation and linking.

---

# Example Project

```text
Calculator/
│
├── build.txt
├── main.cpp
├── Math.cpp
└── Math.h
```

build.txt

```text
source=main.cpp Math.cpp

output=Calculator

compiler=clang++

flags=-std=c++20 -O2
```

Running

```sh
slop
```

produces

```text
Calculator
```

---

# Third-Party Libraries

Slop can build projects using external libraries provided the required compiler and linker options are supplied through `flags=`.

Examples include:

* OpenCV
* Boost
* ZeroMQ
* SDL2
* OpenSSL
* GLFW
* fmt
* spdlog
* Many other standard C++ libraries

Example:

```text
flags=-I/usr/local/include -L/usr/local/lib -lboost_system
```

---

# How Slop Works

For every source file Slop generates:

* an object file (`.o`)
* a dependency file (`.d`)

using compiler dependency generation:

```sh
clang++ -MMD -MP
```

Example dependency file:

```text
main.o: main.cpp Player.h Math.h
```

Whenever any dependency becomes newer than its object file, only that source file is rebuilt.

After compilation, Slop compares every object file against the executable.

If at least one object file is newer, the executable is relinked.

Otherwise, nothing is rebuilt.

This process is called an **incremental build**.

---

# Example

First build:

```text
$ slop

Compiling main.cpp
Compiling Player.cpp
Compiling Math.cpp

Linking Game

Build finished successfully!
```

Running again immediately:

```text
$ slop

Build finished successfully!
```

Editing `Player.h`:

```text
$ slop

Recompiling Player.cpp

Linking Game

Build finished successfully!
```

Only the affected source file is rebuilt.

---

# Current Features

* Incremental compilation
* Incremental linking
* Automatic dependency generation (`.d`)
* Automatic object generation (`.o`)
* Automatic header dependency tracking
* Multiple source file support
* Recursive source discovery
* Automatic executable naming
* Optional `build.txt`
* Custom compiler support
* Custom compiler flags
* Third-party library support through `flags=`
* System-wide installation (`slop`)
* No Makefiles required
* No CMake required
* Self-hosting (Slop can rebuild itself)

---

# Current Limitations

Current limitations include:

* One executable target per project
* No parallel compilation
* No Debug/Release build profiles
* No separate compile flags and linker flags
* No custom pre-build or post-build commands
* Windows support has not yet been implemented

---

# Why Slop?

Slop provides a lightweight alternative to writing long compiler commands or maintaining Makefiles for small and medium-sized C++ projects.

It automatically:

* Finds source files
* Tracks header dependencies
* Performs incremental compilation
* Links only when necessary
* Supports custom compilers
* Supports compiler and linker flags

allowing an entire project to be built with a single command:

```sh
slop
```

---

# License

This project is open source.

Feel free to modify, extend, and use Slop in your own projects.