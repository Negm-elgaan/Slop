# Slop

Slop is a lightweight C++ build system that automatically performs incremental builds.

Instead of recompiling an entire project every time, Slop:

* Compiles only source files that have changed.
* Detects changes in included header files using dependency files (`.d`).
* Recompiles only the affected source files.
* Relinks the executable only when necessary.
* Automatically discovers all `.cpp` files when no `build.txt` is present.
* Searches subdirectories recursively in automatic mode.

No Makefiles or CMake are required.

---

# Requirements

* FreeBSD or Linux
* Clang++
* C++17 or later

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

You can now run Slop from any directory simply by typing:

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

---

# Getting Started

Slop supports **two build modes**.

---

## Automatic Mode (No build.txt)

If no `build.txt` exists in the current directory, Slop automatically:

* Searches the current directory **and all subdirectories** for `.cpp` files.
* Compiles every discovered source file.
* Generates dependency (`.d`) files automatically.
* Recompiles only modified source files.
* Links only when required.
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

automatically builds

```text
PhysicsEngine
```

No configuration file is required.

---

## Configured Mode (build.txt)

If a file named `build.txt` exists, Slop uses it instead of automatic discovery.

Example directory:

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

Run

```sh
slop
```

or

```sh
Slop
```

---

# Creating build.txt

The file contains two entries.

```text
source=main.cpp Player.cpp Math.cpp

output=Game
```

---

## source=

Lists every C++ source file that belongs to the project.

Example

```text
source=main.cpp
```

Multiple files

```text
source=main.cpp Player.cpp Renderer.cpp Window.cpp
```

Only `.cpp` files should be listed.

Do **not** list header files.

Incorrect

```text
source=main.cpp Player.h
```

Correct

```text
source=main.cpp Player.cpp
```

---

## output=

Specifies the executable name.

Example

```text
output=Game
```

or

```text
output=Calculator
```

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

# How Slop Works

For every source file Slop generates

* an object file (`.o`)
* a dependency file (`.d`)

using Clang's dependency generation:

```sh
clang++ -MMD -MP
```

Example dependency file

```text
main.o: main.cpp Player.h Math.h
```

Whenever one of the listed files becomes newer than its object file, Slop recompiles only that source file.

After compilation, Slop compares every object file against the executable.

If at least one object file is newer, the executable is linked again.

Otherwise nothing is rebuilt.

This process is known as an **incremental build**.

---

# Example

First build

```text
$ slop

Compiling main.cpp
Compiling Player.cpp
Compiling Math.cpp

Linking Game

Build finished successfully!
```

Running again immediately

```text
$ slop

Build finished successfully!
```

Editing `Player.h`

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
* Automatic header dependency tracking
* Automatic linking
* Multiple source file support
* Recursive source discovery
* Automatic executable naming
* Optional `build.txt`
* Simple configuration
* Automatic dependency generation (`.d`)
* Automatic object generation (`.o`)
* Can be installed as a system command (`slop`)
* No Makefiles required
* No CMake required

---

# Limitations

Current limitations include:

* Compiler options cannot yet be specified
* Include directories (`-I`) are not supported
* Library directories (`-L`) are not supported
* External libraries (`-l`) are not supported
* Parallel compilation is not implemented
* Debug/Release configurations are not supported
* Windows support is not yet available

---

# Why Slop?

Slop provides a simple alternative to writing long compiler commands or maintaining Makefiles for small and medium-sized C++ projects.

It automatically:

* Finds source files
* Tracks header dependencies
* Performs incremental compilation
* Links only when necessary

allowing you to build an entire project with a single command:

```sh
slop
```

---

# License

This project is open source.

Feel free to modify, extend, and use Slop in your own projects.