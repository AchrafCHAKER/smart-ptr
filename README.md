# smart-ptr

A small C++23 project for learning and experimenting with smart pointer
implementations.

The repository contains a more complete single-object `UniquePtr` implementation
and simpler training versions of `UniquePtr`, `SharedPtr`, and `WeakPtr`.

## Requirements

- CMake 3.20 or newer
- A C++ compiler with C++23 support
- Bash-compatible shell
- `clang-format`, if you want to apply the repository style automatically

## Project Layout

- `include/unique_ptr.hpp` - main move-only `UniquePtr<T, Deleter>`
  implementation
- `include/training_unique_ptr.hpp` - compact training implementation of a
  unique pointer
- `include/training_shared_ptr.hpp` - compact training implementation of shared
  and weak pointers
- `src/main.cpp` - simple executable entry point
- `lib/headers.h` - common precompiled header used by the executable target
- `CPP_STYLE.md` - project C++ style guide
- `.clang-format` - formatter configuration
- `build/` - generated CMake build directory

## Build and Run

Use the helper scripts:

```bash
./build.sh
./run.sh
```

Or build and run in one step:

```bash
./build_and_run.sh
```

Clean generated build output:

```bash
./clean.sh
```

You can also use CMake directly:

```bash
cmake -S . -B build
cmake --build build
./build/smart-ptr
```

## Usage Examples

Main `UniquePtr`:

```cpp
#include "unique_ptr.hpp"

int main()
{
    UniquePtr<int> value = makeUnique<int>(42);

    if (value)
    {
        return *value;
    }

    return 0;
}
```

Training `SharedPtr` and `WeakPtr`:

```cpp
#include "training_shared_ptr.hpp"

int main()
{
    training::SharedPtr<int> shared(new int(7));
    training::WeakPtr<int> weak(shared);

    training::SharedPtr<int> locked = weak.lock();
    return locked ? *locked : 0;
}
```

## Implemented Features

`UniquePtr<T, Deleter>`:

- Single-object ownership
- Move construction and move assignment
- Deleted copy construction and copy assignment
- Custom deleter support
- `release`, `reset`, `swap`, `get`, dereference, and boolean conversion
- `makeUnique` helper

Training pointers:

- `training::UniquePtr<T>` for the core move-only ownership model
- `training::SharedPtr<T>` with atomic strong reference counting
- `training::WeakPtr<T>` with weak reference counting and `lock`
- `training::makeUnique` and `training::makeShared` helpers

## Style

C++ code follows [CPP_STYLE.md](CPP_STYLE.md). Run `clang-format` before
committing changes:

```bash
clang-format -i src/*.cpp include/*.hpp lib/*.h
```

## Notes

These implementations are for learning and practice. For production C++ code,
prefer the standard library smart pointers: `std::unique_ptr`, `std::shared_ptr`,
and `std::weak_ptr`.
