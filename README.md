Slop — User Manual

A tiny build system for C and C++. One config file. No Makefile.

Version 0.8.1 (beta) — targets Linux, macOS, Windows/MinGW-w64, and FreeBSD. Linux is the well-tested path; Windows support landed recently and is usable but newer. The config has ordering rules and there are two known crash bugs on malformed input. See Known Limitations.

---

Table of Contents

1. What Slop Does
2. Installation
3. Quick Start
4. The build.txt File
5. Config Keys
6. Ordering Rules — Read This First
7. Command-Line Reference
8. Multiple Targets
9. Target Dependencies
10. Static Libraries
11. Directory Sources
12. Auto-Discovery Mode
13. Incremental Builds
14. Delegating to Other Languages
15. Known Limitations
16. Error Messages → Causes
17. Full Examples

---

1. What Slop Does

Slop reads a config file (default: build.txt) and:

1. Finds every source file listed under source=.
2. Compiles each one to a .o file using compiler= (default: clang++).
3. Links all .o files into the file named by output=.
4. Tracks header dependencies via .d files, so only changed files rebuild.
5. Respects depends= between targets — build order is computed by topological sort, and rebuilds propagate across targets.

The result is C and C++ builds driven by a config file instead of a Makefile, with per-target language selection and target dependency ordering for projects that mix them.

Slop does not try to be a general-purpose build system. It does not reimplement your compiler, does not sandbox builds, does not manage dependencies, and does not know anything about Go, Rust, or Cargo natively. For languages with their own build systems, see Delegating to Other Languages.

Supported platforms: Linux, macOS, Windows/MinGW-w64, and FreeBSD. MSVC is not supported.

---

2. Installation

Linux / macOS

```sh
g++ -O2 -std=c++20 -fopenmp Slop.cpp main.cpp -o Slop
sudo mv Slop /usr/local/bin/
```

-fopenmp is optional. Without it, files compile one at a time instead of in parallel.

FreeBSD

FreeBSD uses clang as the default compiler. The base-system clang does not include OpenMP support — install gcc from ports if you want parallel file compilation, or accept serial compilation with base clang.

```sh
# Option 1: base clang — no OpenMP, files compile serially
clang++ -O2 -std=c++20 Slop.cpp main.cpp -o Slop
sudo mv Slop /usr/local/bin/

# Option 2: gcc from ports — with OpenMP, files compile in parallel
pkg install gcc
g++ -O2 -std=c++20 -fopenmp Slop.cpp main.cpp -o Slop
sudo mv Slop /usr/local/bin/
# Note: if pkg installs a version-suffixed binary (g++12, g++13), use that name
```

FreeBSD behaves identically to Linux at runtime — no .exe suffix, slop run executes ./prog as expected, incremental builds work.

Windows (MinGW-w64)

Requires the MinGW-w64 UCRT64 toolchain (available through MSYS2: mingw-w64-ucrt-x86_64-gcc).

```sh
# In an MSYS2 MinGW-w64 UCRT64 terminal:
g++ -O2 -std=c++20 -fopenmp Slop.cpp main.cpp -o Slop.exe
```

Note: MSVC (cl.exe) is not supported. Only MinGW-w64 works.

Verify installation

```sh
slop --version
```

Prints the version string. If this works, Slop is installed correctly.

---

3. Quick Start

Windows users: every output= value must include .exe (e.g. output=prog.exe). See Windows notes at the bottom of this section before running any example. FreeBSD users: behaves like Linux — no .exe suffix, no special notes needed.

3a. Single-file C++ program

Create main.cpp:

```cpp
#include <iostream>
int main() { std::cout << "hello\n"; return 0; }
```

Create build.txt:

```
source=main.cpp
output=prog
```

Build and run:

```sh
slop
./prog
# hello
```

On Windows, change output=prog to output=prog.exe, then run prog.exe.

3b. Single-file C program

Create main.c:

```c
#include <stdio.h>
int main(void) { printf("hello\n"); return 0; }
```

Create build.txt:

```
compiler=gcc
source=main.c
output=prog
```

Build and run:

```sh
slop
./prog
# hello
```

The compiler=gcc line tells Slop to use gcc (which compiles .c files as C). extensions=.c is not required for explicit .c files — main.c becomes main.o automatically. extensions= is required for directory sources with C files (see Directory Sources and Known Limitations).

3c. Multi-file C++ program

```
source=main.cpp util.cpp helper.cpp
output=prog
```

Each file compiles to its own .o (main.o, util.o, helper.o), then all are linked into prog.

3d. Multi-file C program

```
compiler=gcc
source=main.c util.c helper.c
output=prog
```

Each file compiles to main.o, util.o, helper.o, then links into prog.

3e. Two targets with a dependency

```
# library
compiler=gcc
extensions=.c
source=lib/
output=libfoo.a
#
# application — depends on the library
source=app/
output=app
depends=libfoo.a
```

slop builds libfoo.a first, then app — even if app is listed first in the file. If libfoo.a rebuilds, app relinks automatically. See Target Dependencies for details.

Windows notes

Three things to know if you're on Windows/MinGW:

1. output= must include .exe — write output=prog.exe, not output=prog. MinGW produces prog.exe, but Slop's file existence checks look for the exact name you wrote. If you omit .exe, Slop will think the binary doesn't exist and re-link every build. slop clean also won't remove it.
2. slop run invokes cmd.exe /c prog.exe — this works from the current directory, but if it fails with "The system cannot find the path specified," run the binary manually.
3. Incremental builds work on Windows/MinGW-w64 as of 0.8.1. If you observe otherwise, run slop clean once to clear any leftover state, then rebuild.

FreeBSD notes

FreeBSD behaves like Linux at runtime — no .exe suffix, slop run executes ./prog as expected, incremental builds work. The only FreeBSD-specific concern is at compile time (see Installation — base clang has no OpenMP).

---

4. The build.txt File

· One key per line. Format: key=value.
· No quotes needed. Everything after = up to end of line is the value.
· Whitespace-separated lists for source=, extensions=, and depends=.
· # on its own line separates targets (see Multiple Targets).
· Keys are case-sensitive. source= works, Source= does not.

Default file

If build.txt exists in the current directory, running slop with no arguments uses it.

Custom file

```sh
slop build myconfig.txt
```

Whitespace rules

· Leading and trailing whitespace on a line is tolerated.
· Blank lines are ignored.
· Do not put spaces before = in a key — source = main.cpp will not parse. Write source=main.cpp.

---

5. Config Keys

Key Required Description
source= Yes (unless build_command=) Files or directories to build.
output= Yes Output filename. Ends in .a → static library. Otherwise → executable. On Windows, include .exe.
compiler= No Compiler executable. Default: clang++. Used for both compile and link.
flags= No Extra flags. Passed to both compile and link.
extensions= No Extensions to recognize, e.g. .c .cpp. Enables directory scanning for non-.cpp files and object-name disambiguation.
build_command= No Single shell command that builds the whole target. When set, source=, compiler=, flags= are ignored.
depends= No Space-separated list of target output= values or file paths this target depends on. Enforces build order and propagates staleness. See Target Dependencies.

Details

source= — space-separated list. Each entry is either:

· A source file (main.cpp, util.c, etc.) — compiled directly.
· A directory (src/) — recursively scanned for files matching extensions= (or .cpp if extensions is empty).

output= — the artifact to produce.

· output=prog → executable named prog (Linux/macOS/FreeBSD).
· output=prog.exe → executable named prog.exe (Windows).
· output=libfoo.a → static library (built with ar rcs).

Windows callout: always include .exe. Without it, Link(), Clean(), and std::filesystem::exists() will look for a file named prog while MinGW produces prog.exe, leading to a phantom re-link on every build.

compiler= — used as both compile driver and link driver. Default is clang++. For C projects, use gcc or clang. For C++, use g++ or clang++.

flags= — appended to both compile and link commands. Use for optimization, warnings, include paths, standard version:

```
flags=-O2 -Wall -std=c++20 -Iinclude
```

Caution: since flags= goes to both phases, avoid link-only flags (-shared, -fPIC, -lm, -Wl,...) in mixed builds — they'll also be passed to the compiler, where they have different meanings.

extensions= — space-separated. Two effects:

1. Directory scanning: when a source= entry is a directory, only files with these extensions are picked up.
2. Object filename disambiguation: main.c → main_c.o, main.cpp → main_cpp.o. Prevents collisions in mixed-language projects.

build_command= — see Delegating to Other Languages.

depends= — see Target Dependencies.

---

6. Ordering Rules — Read This First

Slop's parser has hard ordering constraints in build.txt. Violating any of them causes confusing errors. This is a known design constraint, not a bug.

Rule 1: source= must come before output=

✅ Works:

```
source=main.cpp
output=prog
```

❌ Broken:

```
output=prog
source=main.cpp
```

Rule 2: Nothing between source= and output=

The parser treats everything between source= and output= as part of the source list. So flags=, compiler=, build_command=, and depends= must come before source= or after output=. Never in between.

✅ Works (flags before source):

```
compiler=gcc
flags=-O2
source=main.c
output=prog
```

✅ Also works (flags after output):

```
source=main.c
output=prog
compiler=gcc
flags=-O2
```

❌ Broken (flags=-O2 becomes a source filename):

```
source=main.c
flags=-O2
output=prog
```

Error: no such file 'flags=-O2'.

Rule 3: extensions= must come before source=

The extensions= line is parsed by scanning from its own position up to the source= position. If source= comes first, extensions= captures the wrong text.

✅ Works:

```
extensions=.c
source=main.c
output=prog
```

❌ Broken:

```
source=main.c
extensions=.c
output=prog
```

Rule 4: depends= must be at the end of the target block

depends= is parsed by scanning from its position to the first newline in the remaining text. It works correctly when depends= is either:

· On the first line of a target block (before extensions=, compiler=, etc.), OR
· On the last line of a target block (after output=, before # or EOF)

Placing depends= in the middle of a block causes it to consume everything up to the next newline — which includes any subsequent keys as fake dependencies.

✅ Works (depends at end of block):

```
extensions=.cpp
compiler=g++
source=app/
output=app
depends=libfoo.a
```

✅ Also works (depends at start of block):

```
depends=libfoo.a
extensions=.cpp
compiler=g++
source=app/
output=app
```

❌ Broken (depends in middle — output=app becomes a fake dependency):

```
source=app/
depends=libfoo.a
output=app
```

Recommendation: put depends= at the end of the block, after output=. This is the most natural placement and matches most use cases.

Safe order for every target

```
extensions=...       (optional)
compiler=...         (optional)
flags=...            (optional)
build_command=...    (optional; if used, omit source=)
source=...           (required unless build_command=)
output=...           (required)
depends=...          (optional; must be at end of block)
```

When in doubt, use this exact order.

---

7. Command-Line Reference

Command What it does
slop Build using build.txt (or auto-discover if none exists).
slop build <file> Build using a custom config file.
slop compile Compile only. No link.
slop link Link only. Currently only works as part of slop build — standalone slop link does nothing. See Known Limitations.
slop rebuild Clean, then build.
slop run Build, then execute every non-static output in order.
slop clean Remove all .o files, .d files, and outputs.
slop clean dep Remove only .d files.
slop clean obj Remove only .o files.
slop clean output Remove only outputs (binaries and .a files).
slop --version Print version.

Note: slop build <file> requires a filename argument. To build with the default build.txt, use plain slop (no arguments).

---

8. Multiple Targets

Separate targets with # on its own line. Each block is an independent build unit:

```
# C library
compiler=gcc
extensions=.c
source=lib/
output=libfoo.a
#
# C++ app that links the library
compiler=g++
source=app/
flags=-L. -lfoo
output=app
depends=libfoo.a
#
# Second C++ app
source=tools/
output=gen
```

slop builds all three. The build order is not file order — it's computed by topological sort using the depends= graph. In the example above:

· libfoo.a has no dependencies → builds first
· app depends on libfoo.a → builds after
· gen has no dependencies → builds whenever (file order among independent targets)

slop run runs every non-static output, in topological order. In the example above, it runs ./app then ./gen.

Per-target isolation: each target has its own extensions=, compiler=, flags=, build_command=, and depends=. A target configured for C doesn't leak settings into the next target.

Cycle detection: if depends= has a cycle (A depends on B, B depends on A), Slop silently does nothing — no error, no output. See Known Limitations.

---

9. Target Dependencies

depends= is a per-target key that declares: "this target must build after the listed targets, and if any of them changes, rebuild me."

Syntax

```
source=app/
output=app
depends=libfoo.a libbar.a
```

· Space-separated list of dependencies
· Each dependency is either:
  · A target's output= value — the target is built first, and the graph edge dep → current is added
  · A path to an existing file — no build ordering (it already exists), but its timestamp is checked
· If a dependency matches neither a target output nor an existing file → error at parse time

What depends= does

Two effects, in combination:

1. Build ordering — depends=libfoo.a on target app means "build libfoo.a first." The graph records this edge; Kahn's algorithm sorts app after libfoo.a regardless of file order.

2. Staleness propagation — if libfoo.a was rebuilt (its file's mtime is newer than app's output), app relinks. If libfoo.a hasn't changed, app doesn't relink.

What depends= does NOT do

It does not link anything. If app needs libfoo.a linked in, you must add it to flags=:

```
source=app/
output=app
depends=libfoo.a
flags=libfoo.a
```

or conventionally:

```
depends=libfoo.a
flags=-L. -lfoo
```

depends= is about ordering and staleness — not about what goes on the linker command line. This is the same separation as extensions= (which files) vs compiler= (which tool) — different concerns, different keys.

Why not auto-link? Because depends= also works for non-link inputs: generated headers, data files, config files. If depends= auto-linked, depends=schema.h would try to pass a header to the linker (harmless but noise), and depends=config.json would try to link a JSON file (worse). The user controls the linker inputs via flags=.

External dependencies

A dependency can be a file that no target produces:

```
source=app/
output=app
depends=/usr/lib/libbar.a
```

No graph edge (there's no target to order against), but the timestamp is checked. If /usr/lib/libbar.a is newer than app, app relinks.

Missing dependencies

If a depends= entry is neither a target output nor an existing file:

```
Error cannot find dependency file "libofoa.a" !
```

This is an error at parse time — before any compilation. The check is: "does any target produce this, OR does this file exist on disk?" A typo like libofoa.a (missing 'a') triggers the error immediately.

Rebuild propagation example

```
# library
source=lib/
output=libfoo.a
#
# application
source=app/
output=app
depends=libfoo.a
flags=libfoo.a
```

Sequence:

1. slop → builds libfoo.a, then app. Both binaries exist.
2. slop → silent. Nothing changed.
3. Edit lib/foo.cpp, then slop → libfoo.a rebuilds (source changed), then app relinks (dep libfoo.a is newer). Both updated.
4. slop → silent. Nothing changed.

With C libraries and C++ apps

```
# C library
compiler=gcc
extensions=.c
source=lib/
output=libfoo.a
#
# C++ application
compiler=g++
source=app/
output=app
depends=libfoo.a
flags=-L. -lfoo
```

libfoo.a builds with gcc (C sources), app builds with g++ (C++ sources), and the ordering + staleness propagate via depends=libfoo.a.

---

10. Static Libraries

If output= ends in .a, Slop produces a static library instead of an executable:

```
extensions=.cpp
source=util.cpp helper.cpp
output=libutil.a
```

After compiling util.o and helper.o, Slop runs:

```sh
ar rcs libutil.a util.o helper.o
```

.a targets are skipped by slop run and by the final link pass — they don't get executed, and they don't need to be linked into anything.

To link against a .a from another target, use flags= (not depends= — depends= is ordering only):

```
source=app/
output=app
depends=libutil.a
flags=-L. -lutil
```

Note: -L. adds the current directory to the linker's search path; -lutil tells it to link libutil.a. depends=libutil.a orders the build so libutil.a is produced first.

---

11. Directory Sources

If a source= entry is a directory, Slop scans it recursively:

```
source=src/
output=app
```

With no extensions=, this finds every .cpp file under src/ and its subdirectories.

With extensions=.c:

```
extensions=.c
compiler=gcc
source=src/
output=app
```

Finds every .c file under src/.

You can mix files and directories:

```
source=main.cpp src/ util.cpp
output=app
```

Slop processes each entry — main.cpp directly, src/ as a scan, util.cpp directly.

Important: directory scanning respects extensions=. If source=src/ (a directory) and no extensions=, only .cpp files are found — .c, .cc, and other extensions are silently ignored. To pick up C files from a directory, you must set extensions=.c.

---

12. Auto-Discovery Mode

If no build.txt exists and you run slop with no arguments, it:

1. Scans the current directory recursively for all .cpp files.
2. Uses the current directory's name as output.
3. Uses clang++ as compiler.

Example:

```sh
mkdir myproj && cd myproj
echo 'int main(){ return 0; }' > main.cpp
slop
./myproj
```

Auto-discovery finds only .cpp files. It ignores .c, .cc, .cxx, and every other extension. If you need C or a different extension, write a build.txt.

---

13. Incremental Builds

Slop avoids recompiling unchanged files via two mechanisms.

Timestamps

If main.o is newer than main.cpp, main.cpp is not recompiled.

Dependency files

When a source file is compiled, the compiler is invoked with -MMD -MP, which makes it write a .d file next to the object file. The .d file lists every header the source includes.

On subsequent builds, Slop reads the .d file. If any listed header is newer than the .o, the source is recompiled.

If the .d file is missing or unreadable, Slop rebuilds the source — safer than assuming it's up to date.

How to verify

```sh
slop    # full build — everything compiles
slop    # silent — no recompile
slop    # silent — no recompile
```

If the second and third runs recompile, something is wrong. Check ls *.d to see what dep files exist.

Windows: this works on MinGW-w64 as of 0.8.1. If you observe full rebuilds on every run, ensure your output= includes .exe — see Windows notes in the Quick Start section.

FreeBSD: works like Linux — no .exe suffix, incremental builds function normally.

What it doesn't cover

· Changes to compiler flags are not detected. If you edit flags= in build.txt, Slop doesn't know the .o files are stale. Run slop clean obj first.
· Changes to compiler= are not detected. Same fix: slop clean obj first.
· Files added or removed from a directory source are picked up, because the directory is rescanned on every invocation.

Dependency-driven rebuilds

When a target has depends=, changes to the dependency also trigger relinks:

```
# library
source=lib/
output=libfoo.a
#
# application
source=app/
output=app
depends=libfoo.a
flags=libfoo.a
```

If you edit lib/foo.cpp:

· libfoo.a rebuilds (source changed)
· app relinks (dep libfoo.a is newer than app)

If you edit app/main.cpp:

· app.o rebuilds (source changed)
· app relinks (object newer than output)
· libfoo.a does not rebuild

---

14. Delegating to Other Languages

For languages with their own build systems — Go, Rust, Zig, anything invoked as a single command — use build_command= instead of source=:

```
build_command=go build -o svc ./cmd/svc
output=svc
```

What happens:

· Compile() runs go build -o svc ./cmd/svc as one shell command.
· Link() skips this target — the Go toolchain already produced svc.
· Run() runs ./svc.
· Clean() deletes svc.

Incrementality is handled by the toolchain. Go's build cache decides what needs rebuilding. Cargo's cache. Zig's cache. Slop just runs the command and trusts the result.

You can mix delegated and managed targets in the same build.txt:

```
# Go service
build_command=go build -o svc ./cmd/svc
output=svc
#
# C++ helper
extensions=.cpp
compiler=g++
source=helper/
output=helper
```

slop builds both. Order matters — put helper before svc, or use depends= to enforce the order:

```
# C++ helper
compiler=g++
source=helper/
output=helper
#
# Go service
build_command=go build -o svc ./cmd/svc
output=svc
depends=helper
```

What doesn't work with build_command=

· Run() uses ./<output> (or <output> on Windows). Fine for executables. For a build_command that produces a directory or a non-executable artifact, slop run will fail on that target. Use slop build and run manually if needed.
· depends= still works — build_command targets participate in the dependency graph like any other target.
· No incremental detection by Slop. The toolchain handles it.

Supported examples

Language Command
Go go build -o svc ./cmd/svc
Rust cargo build --release with output=target/release/app
Zig zig build-exe src/main.zig with output=main
Makefile in subdir make -C subproject with output=subproject/out

---

15. Known Limitations

These are real bugs and design constraints in the current release.

Bug 1: Segfault on empty output=

If output= has no value:

```
output=
```

The parser reads past the end of the string when checking for .a extension. Usually segfaults, occasionally silent corruption.

Workaround: Never leave output= empty.

Bug 2: No per-file compiler selection

compiler= applies to the whole target. You cannot build a single target that mixes .c and .cpp files with different compilers (gcc for C, g++ for C++) unless you split into two targets.

Workaround: Split mixed-language projects into multiple targets (see Multiple Targets and Static Libraries).

Bug 3: No separate linker flags

flags= goes to both compile and link. There's no way to pass a flag only at link time (e.g. -lm, -shared, -Wl,...).

Workaround: For pure link flags, add them via flags= and accept that they'll also be passed to the compiler. For -lm and similar, this usually works fine.

Bug 4: Cycle detection is silent

If depends= has a cycle — A depends on B, B depends on A — the graph's topological sort returns an empty list. Slop then iterates over zero targets in both Compile() and Link(), does nothing, and returns 0 (success).

Effect: slop prints "build finished successfully!" and produces no binaries. The user has no indication that anything went wrong.

Workaround: Ensure your depends= graph is acyclic. If slop does nothing with a fresh build, check for cycles manually.

Bug 5: slop link standalone does nothing

Link() uses a member indices vector populated only by Compile(). If you run slop link alone (without a preceding compile in the same process), indices is empty, both loops that iterate it do nothing, and the command returns 0 with no output.

Workaround: Use slop build or slop rebuild instead of slop link. Both call Compile() first, so indices is populated by the time Link() runs.

Bug 6: depends= must be at end of block

depends= is parsed by scanning to the first newline. It works correctly when placed at the very start or very end of a target block, but middle placement causes subsequent keys to be parsed as fake dependencies. See Ordering Rule 4.

Workaround: Always place depends= at the end of the target block, after output=.

---

16. Error Messages → Causes

Error Likely cause
no such file 'on.c' or o/main.c or similar corrupted name Legacy error from older Slop versions. If you see this, ensure extensions= is set correctly, or upgrade to 0.8.1 where the object filename logic is fixed.
no such file 'flags=-O2' flags= was placed between source= and output=. Move it before source= or after output=.
no such file 'compiler=gcc' compiler= was placed between source= and output=. Same fix.
no such file 'build_command=...' Same ordering issue — build_command= must appear before source=.
no such file 'depends=...' depends= was placed between source= and output=. Move it after output= (or before all other keys).
sh: 1: g++: not found compiler= is not on your PATH. Install it or fix the name.
ar: 'libfoo.a': No such file or directory The output path for a static library points to a directory that doesn't exist. Create it first.
clang++: error: ... (specific file:line) Actual compile error in your source code. Fix the source.
Linking failed! Unresolved symbols. Add the missing -lfoo to flags=, and ensure the library is in a -L path.
Error cannot find dependency file "foo.a" ! A depends= entry doesn't match any target output= and doesn't exist on disk. Fix the spelling or provide the file.
Segfault, no message output= is empty (Bug 1). See Known Limitations.
no such file 'svc' after build_command= The build_command succeeded but didn't produce output=. Check that the command produces a file with that exact name.
Windows: slop re-links on every run, or slop clean doesn't remove the binary output= is missing .exe. Write output=prog.exe.
Wrong Argument! Unknown argument to slop clean. Valid: dep, obj, output.
slop exits 0 with no output but binaries aren't produced Cycle in depends= (Bug 4), or you placed depends= in the middle of a block so keys leaked into the dependency list (Bug 6). Check for cycles and verify depends= placement.

---

17. Full Examples

Example 1: Hello World (C++)

Files: main.cpp

```
source=main.cpp
output=hello
```

```sh
slop && ./hello
```

Windows: output=hello.exe, then hello.exe.

Example 2: Multi-file C++ with flags

Files: main.cpp, util.cpp, util.h, include/

```
compiler=g++
flags=-O2 -std=c++20 -Wall -Iinclude
source=main.cpp util.cpp
output=app
```

Example 3: Single C file

Files: main.c

```
compiler=gcc
source=main.c
output=prog
```

No extensions= needed for a single explicit C file.

Example 4: Multi-file C

Files: main.c, util.c, util.h

```
compiler=gcc
flags=-Wall -O2
source=main.c util.c
output=prog
```

Example 5: Static library + executable (C++)

Files: lib/a.cpp, lib/b.cpp, app/main.cpp

```
compiler=g++
source=lib/
output=libstuff.a
#
compiler=g++
source=app/
flags=-L. -lstuff
output=app
depends=libstuff.a
```

```sh
slop && ./app
```

Note: depends=libstuff.a enforces ordering and triggers relink when the library changes. flags=-L. -lstuff tells the linker where to find the library and what to link. Both are needed.

Example 6: C library + C++ executable

Files: lib/*.c, app/*.cpp

```
extensions=.c
compiler=gcc
source=lib/
output=libfoo.a
#
compiler=g++
source=app/
flags=-L. -lfoo
output=app
depends=libfoo.a
```

Note: extensions=.c is required on the library target because source=lib/ is a directory — the scan needs to know to pick up .c files.

Example 7: Two independent executables

Files: server/main.cpp, client/main.cpp

```
source=server/main.cpp
output=server
#
source=client/main.cpp
output=client
```

```sh
slop
./server
./client
```

Windows: output=server.exe and output=client.exe.

Example 8: Directory sources with multiple extensions

Files: src/a.cpp, src/b.cc

```
extensions=.cpp .cc
compiler=g++
source=src/
output=app
```

Finds every .cpp and .cc under src/.

Example 9: Custom config file for a debug build

Files: debug.txt, main.cpp, util.cpp

debug.txt:

```
compiler=g++
flags=-g -O0 -fsanitize=address -std=c++20
source=main.cpp util.cpp
output=app_debug
```

```sh
slop build debug.txt
./app_debug
```

Example 10: Go binary

Files: cmd/svc/main.go, go.mod

```
build_command=go build -o svc ./cmd/svc
output=svc
```

```sh
slop
./svc
```

Windows: output=svc.exe. go build produces svc.exe on Windows by default, so match it.

Example 11: Mixed C++ and Go

Files: helper/*.cpp, svc/main.go

```
# C++ helper
compiler=g++
source=helper/
output=helper
#
# Go service
build_command=go build -o svc ./svc
output=svc
depends=helper
```

```sh
slop
./helper
./svc
```

depends=helper ensures helper builds before svc — useful if svc invokes helper at runtime.

Example 12: Auto-discovery (no build.txt)

```sh
mkdir proj && cd proj
echo 'int main(){ return 0; }' > main.cpp
slop
./proj
```

Finds main.cpp, builds to ./proj.

Example 13: Cleaning

```sh
slop clean           # removes all .o, .d, and outputs
slop clean dep       # removes only .d
slop clean obj       # removes only .o
slop clean output    # removes only binaries and .a files
```

Use slop clean obj after changing compiler= or flags= to force a full recompile.

Example 14: Diamond dependency

Files: core/a.cpp, lib1/b.cpp, lib2/c.cpp, app/main.cpp

```
# shared core
compiler=g++
source=core/
output=libcore.a
#
# lib1 depends on core
compiler=g++
source=lib1/
output=liblib1.a
depends=libcore.a
#
# lib2 depends on core
compiler=g++
source=lib2/
output=liblib2.a
depends=libcore.a
#
# app depends on both libs
compiler=g++
source=app/
output=app
depends=liblib1.a liblib2.a
flags=-L. -llib1 -llib2 -lcore
```

slop builds libcore.a first (nothing depends on nothing), then liblib1.a and liblib2.a in dependency order, then app. If libcore.a rebuilds, both libs and app rebuild.

---

Appendix: Why the ordering rules exist

Slop's config parser uses string-position arithmetic on the whole config file rather than a structured key-value parser. This keeps the code short but introduces the ordering constraints in Section 6. If you hit an ordering error, the fix is always the same: reorder to

```
extensions= → compiler= → flags= → build_command= → source= → output= → depends=
```

If you're used to Make or CMake, think of build.txt as having a fixed skeleton per target, where only the values change.

---

Slop 0.8.1 (beta) — written by a developer who got tired of Makefiles. If something breaks, reorder your config first, then report the bug.