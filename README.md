# Slop

Slop is a lightweight C++ build system that automatically performs incremental builds.

Instead of recompiling an entire project every time, Slop:

* Compiles only source files that have changed.
* Detects changes in included header files using dependency files (`.d`).
* Recompiles only the affected source files.
* Relinks the executable only when necessary.

No Makefiles or CMake are required.

---

# Requirements

* FreeBSD or Linux
* Clang++
* C++17 or later

---

# Getting Started

Place **Slop**, **build.txt**, and all of your project files in the same directory.

Example:

```text
MyProject/
│
├── Slop
├── build.txt
├── main.cpp
├── Player.cpp
├── Player.h
├── Math.cpp
└── Math.h
```

Run Slop from that directory:

```sh
./Slop
```

---

# Creating build.txt

Create a file named **build.txt** in the same directory as **Slop**.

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

Only `.cpp` files should be listed here.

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

Specifies the name of the executable to generate.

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
├── Slop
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
./Slop
```

produces

```text
Calculator
```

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
$ ./Slop

Compiling main.cpp
Compiling Player.cpp
Compiling Math.cpp

Linking Game

Build finished successfully!
```

Running again without changing anything:

```text
$ ./Slop

Build finished successfully!
```

Editing `Player.h`:

```text
$ ./Slop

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
* Simple configuration using `build.txt`
* No Makefiles required
* No CMake required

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

