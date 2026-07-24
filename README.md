# Slop

Slop is a lightweight C++ build system that automatically performs incremental builds.

Instead of recompiling an entire project every time, Slop:

* Compiles only source files that have changed.
* Detects changes in included header files using dependency files (`.d`).
* Recompiles only the affected source files.
* Relinks the executable only when necessary.
* Automatically discovers all `.cpp` files when no `build.txt` is present.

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
clang++ mains.cpp -o Slop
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

If you prefer, you may also install it using its original name:

```sh
cp Slop /usr/local/bin/Slop
chmod +x /usr/local/bin/Slop
```

Then run:

```sh
Slop
```

---

# Getting Started

Slop supports **two modes**:

## 1. Automatic Mode (No build.txt)

If no `build.txt` is present, Slop automatically:

* Finds every `.cpp` file in the current directory.
* Compiles each source file.
* Links them together.
* Uses the **current directory name** as the executable name.

Example:

```text
Calculator/
│
├── main.cpp
├── Math.cpp
├── Math.h
```

Running:

```sh
slop
```

produces:

```text
Calculator
```

No configuration file is required.

---

## 2. Configured Mode (build.txt)

Create a file named **build.txt** inside your project directory.

Example:

```text
MyProject/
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

# Creating build.txt

The file contains two entries:

```text
source=main.cpp Player.cpp Math.cpp

output=Game
```

---

## source=

Lists every C++ source file that belongs to your project.

Example:

```text
source=main.cpp
```

Multiple source files:

```text
source=main.cpp Player.cpp Renderer.cpp Window.cpp
```

Only `.cpp` files should be listed.

Do **not** include header files.

Incorrect:

```text
source=main.cpp Player.h
```

Correct:

```text
source=main.cpp Player.cpp
```

---

## output=

Specifies the executable name.

Example:

```text
output=Game
```

or

```text
output=Calculator
```

---

# Example Project

Directory:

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

# Automatic Mode Example

Directory:

```text
PhysicsEngine/
│
├── main.cpp
├── Engine.cpp
├── Engine.h
├── Math.cpp
└── Math.h
```

There is **no** `build.txt`.

Running:

```sh
slop
```

automatically builds:

```text
PhysicsEngine
```

because the executable name is taken from the current directory.

---

# How It Works

For every source file, Slop generates:

* an object file (`.o`)
* a dependency file (`.d`)

using Clang's dependency generation:

```sh
clang++ -MMD -MP
```

The generated `.d` file lists every header included by that source file.

Example:

```text
main.o: main.cpp Slop.h Math.h
```

If any listed file is newer than `main.o`, only `main.cpp` is recompiled.

After compilation, Slop compares every object file against the executable.

If at least one object file is newer than the executable, the project is linked again.

Otherwise, nothing is rebuilt.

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

Running again without changing anything:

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

Notice that only the affected source file is rebuilt.

---

# Current Features

* Incremental compilation
* Automatic header dependency tracking
* Automatic linking
* Multiple source file support
* Automatic source discovery
* Automatic executable naming
* Optional `build.txt`
* Simple configuration
* No Makefiles required
* No CMake required
* Can be installed as a system command (`slop`)

---

# Limitations

The current version does **not** yet support:

* Compiler options in `build.txt`
* Include directories (`-I`)
* Library directories (`-L`)
* External libraries (`-l`)
* Recursive source discovery
* Parallel compilation
* Debug/Release configurations
* Windows support

---

# License

This project is open source. Feel free to modify and extend it for your own projects.