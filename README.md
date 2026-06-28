# C++ Project Template

Small CMake-based starter for C++ projects.

Use this repository as a base for small C++23 command-line projects. It includes
simple shell helpers for building, running, cleaning generated files, and copying
the template into a new project folder.

## Requirements

- CMake 3.20 or newer
- A C++ compiler with C++23 support
- Bash-compatible shell
- Git, if you want to publish the project to GitHub

## Layout

- `src/` - `.cpp` source files
- `include/` - project headers
- `lib/headers.h` - common/precompiled header
- `build/` - generated CMake build tree
- `log/` - generated run logs

## Quick Start

```bash
./build.sh
./run.sh
./build_and_run.sh
./clean.sh
```

The executable name defaults to the project folder name. Override it when needed:

```bash
PROJECT_NAME=my_app ./build_and_run.sh
```

## Create a Project From This Template

```bash
./create_project.sh my_app ~/dev
```

Then move into the new project and build it:

```bash
cd ~/dev/my_app
./build_and_run.sh
```

## Use CMake Directly

CMake can also be used directly:

```bash
cmake -S . -B build
cmake --build build
./build/<project-folder-name>
```

## GitHub Setup

If this project is newly created and you want to publish it to GitHub, follow the
steps in [GIT_HELPER.md](GIT_HELPER.md).

Short version:

```bash
git status
git add .
git commit -m "Initial commit"
git branch -M main
git remote add origin https://github.com/YOUR_USERNAME/YOUR_REPO.git
git push -u origin main
```

Replace `YOUR_USERNAME/YOUR_REPO` with your GitHub repository path.

## Notes

The build uses C++23, `include/` and `lib/` include paths, common compiler warnings, and `lib/headers.h` as a precompiled header.
