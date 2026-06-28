# C++ Project Skeleton

Small CMake-based starter for C++ projects.

## Layout

- `src/` - `.cpp` source files
- `include/` - project headers
- `lib/headers.h` - common/precompiled header
- `build/` - generated CMake build tree
- `log/` - generated run logs

## Commands

```bash
./build.sh
./run.sh
./build_and_run.sh
./clean.sh
```

Create a new project from this skeleton:

```bash
./create_project.sh my_app ~/dev
```

By default, the executable name is the project folder name. Override it when needed:

```bash
PROJECT_NAME=my_app ./build_and_run.sh
```

CMake can also be used directly:

```bash
cmake -S . -B build
cmake --build build
./build/<project-folder-name>
```

The build uses C++23, `include/` and `lib/` include paths, common compiler warnings, and `lib/headers.h` as a precompiled header.
