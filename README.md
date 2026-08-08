# Slop v2.0

Slop is a lightweight, self-hosting C++ build system designed for fast incremental builds with minimal configuration.

Instead of recompiling an entire project every time, Slop only rebuilds what has changed. It automatically tracks header dependencies, recompiles affected source files, and relinks the executable only when necessary.

When no configuration file is present, Slop automatically discovers every `.cpp` file in the project recursively, making it possible to build many projects without writing any build scripts.

Slop is completely self-hosting—it can rebuild itself using Slop.

No Makefiles. No CMake. Just run:

```sh
slop
```

---

# What's New in v1.7

- Added `run` command
- Added `clean` command
- Added `rebuild` command
- Added `--version`
- Improved automatic project discovery
- Improved recursive directory handling
- Improved incremental rebuild logic
- Improved self-hosting support

---

# Features

- Fast incremental compilation
- Incremental linking
- Automatic dependency generation (`.d`)
- Automatic object generation (`.o`)
- Automatic header dependency tracking
- Recursive source discovery
- Automatic project discovery (no configuration required)
- Optional `build.txt`
- Custom compiler support
- Custom compiler and linker flags
- Third-party library support
- Automatic executable naming
- Self-hosting
- Build command
- Run command
- Clean command
- Rebuild command
- Version command
- No Makefiles required
- No CMake required

---

# Requirements

- FreeBSD or Linux
- C++17 compatible compiler
- Clang++ (default) or GCC

---

# Installation

Compile Slop:

```sh
clang++ mains.cpp Slop.cpp -o Slop
```

Install system-wide:

```sh
cp Slop /usr/local/bin/slop
chmod +x /usr/local/bin/slop
```

or

```sh
cp Slop /usr/local/bin/Slop
chmod +x /usr/local/bin/Slop
```

Verify installation:

```sh
which slop
```

or

```sh
which Slop
```

Display the installed version:

```sh
slop --version
```

---

# Command Line

Build the current project:

```sh
slop
```

Build and immediately run the executable:

```sh
slop run
```

Remove generated files (`.o`, `.d`, and the executable):

```sh
slop clean
```

Force a complete rebuild:

```sh
slop rebuild
```

Display the current version:

```sh
slop --version
```

---

# Getting Started

Slop supports two build modes.

- Automatic Mode
- Configured Mode (`build.txt`)

---

# Automatic Mode

If no `build.txt` exists in the current directory, Slop automatically:

- Searches the current directory recursively
- Finds every `.cpp` source file
- Generates `.o` files
- Generates `.d` dependency files
- Performs incremental compilation
- Performs incremental linking
- Uses the current directory name as the executable name

Example project:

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

# Configured Mode (`build.txt`)

If a file named `build.txt` exists, Slop uses it instead of automatic discovery.

Example project:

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

```text
source=main.cpp Player.cpp Math.cpp

output=Game

compiler=clang++

flags=-std=c++20 -O2
```

Only `source=` and `output=` are required.

`compiler=` and `flags=` are optional.

## source=

Lists every source file that belongs to the project.

Single file:

```text
source=main.cpp
```

Multiple files:

```text
source=main.cpp Player.cpp Renderer.cpp Window.cpp
```

Directories may also be specified. Slop will recursively search them for `.cpp` files.

Example:

```text
source=src engine tests
```

which is equivalent to listing every `.cpp` file inside those directories.

Only source files should be listed.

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

Specifies the compiler Slop should invoke.

Example:

```text
compiler=clang++
```

or

```text
compiler=g++
```

If omitted, Slop defaults to:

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
flags=-Wall -Wextra -pedantic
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
flags=-I/usr/local/include/opencv4 \
-L/usr/local/lib \
-lopencv_core \
-lopencv_imgproc \
-lopencv_highgui
```

Flags are passed during both compilation and linking.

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

Example `build.txt`:

```text
source=main.cpp Math.cpp

output=Calculator

compiler=clang++

flags=-std=c++20 -O2
```

Build:

```sh
slop
```

Run:

```sh
slop run
```

---

# How Slop Works

For every source file Slop generates:

- An object file (`.o`)
- A dependency file (`.d`)

using the compiler's dependency generation:

```sh
clang++ -MMD -MP
```

Example:

```text
main.o: main.cpp Player.h Math.h
```

Whenever one of those dependencies becomes newer than the corresponding object file, only that source file is rebuilt.

After compilation, Slop compares the timestamps of every object file with the executable.

If any object file is newer, the executable is relinked.

Otherwise, nothing happens.

This process is known as an **incremental build**.

---

# Example

First build:

```text
$ slop

Compiling main.cpp
Compiling Player.cpp
Compiling Math.cpp

Linking Calculator

Build finished successfully!
```

Running Slop again immediately:

```text
$ slop

Build finished successfully!
```

Editing `Math.h`:

```text
$ slop

Recompiling Math.cpp

Linking Calculator

Build finished successfully!
```

Only the affected source file is rebuilt.

---

# Third-Party Libraries

Slop supports external libraries through the `flags=` option.

Examples include:

- OpenCV
- Boost
- SDL2
- GLFW
- OpenSSL
- ZeroMQ
- fmt
- spdlog
- and many more.

Example:

```text
flags=-I/usr/local/include -L/usr/local/lib -lboost_system
```

---

# Self-Hosting

Slop is capable of building itself.

Simply enter the Slop source directory and run:

```sh
slop
```

Any modifications to the Slop source code are detected automatically.

Only the modified files are rebuilt before linking a new Slop executable.

---

# Current Limitations

Current limitations include:

- One executable target per project
- No parallel compilation
- No Debug/Release profiles
- No separate compile and linker flags
- No install rules
- No custom pre-build commands
- No custom post-build commands
- No Windows support (planned)

---

# Why Slop?

Slop was designed to remove the need for writing Makefiles or CMake projects for many C++ applications.

Instead of maintaining build scripts, Slop automatically:

- Finds source files
- Tracks header dependencies
- Rebuilds only what changed
- Relinks only when necessary
- Supports custom compilers
- Supports custom compiler flags

Building a project becomes as simple as:

```sh
slop
```

or

```sh
slop run
```

The result is a fast, lightweight build system focused on simplicity while still providing efficient incremental compilation.

---

# Roadmap

Future versions may include:

- Parallel compilation
- Multiple executable targets
- Static library support
- Shared library support
- Build profiles (Debug/Release)
- Separate compiler and linker flags
- Pre-build and post-build commands
- Windows support
- Automatic self-rebuild from any installation
- Colored build output

---

# License

Slop is open source.

You are free to use, modify, distribute, and extend it for personal or commercial projects.

Contributions, bug reports, and feature suggestions are always welcome.
