# C++ Style Guide

This file records the C++ writing style used in this project template. Formatting
is enforced by `.clang-format`; naming conventions are kept here as a human
reference.

## Formatting

Run `clang-format` with the repository `.clang-format` file before committing C++
code.

Main formatting choices:

- Base style: LLVM
- Indentation: 4 spaces, no tabs
- Braces: Allman style, with opening braces on their own line
- Access modifiers: aligned with the class body indentation
- Namespace contents: not indented
- Pointers and references: left aligned, for example `int* value` and `int& value`
- Include order: preserved manually; `.clang-format` does not sort includes
- Column limit: 190 characters
- Short inline member functions: allowed on one line

## Files

Use `snake_case` for C++ source and header file names.

Examples:

- `order_book.cpp`
- `order_book.h`
- `market_data_reader.cpp`

Use `#pragma once` for headers.

```cpp
#pragma once
```

## Includes

Keep include order explicit and readable. Project headers come first, then
standard library headers.

```cpp
#include "order_book.h"

#include <iostream>
#include <vector>
```

## Namespaces

Use `snake_case` for namespace names. Use `PascalCase` for classes and structs.

```cpp
namespace project_name
{
class OrderBook
{
};
}
```

Prefer one top-level namespace matching the project name. Use nested namespace
syntax for modules or sub-areas.

```cpp
namespace project_name::market_data
{
class Reader
{
};
}
```

Do not indent namespace contents. This matches `.clang-format`.

Avoid `using namespace` in header files.

```cpp
// Avoid in headers
using namespace std;
```

In `.cpp` files, prefer explicit names or narrow `using` declarations.

```cpp
using std::cout;
using std::string;
```

## Naming

Use clear names and keep the same prefix rules across the codebase.

| Element | Style | Example |
| --- | --- | --- |
| Classes / structs | `PascalCase` | `OrderBook` |
| Functions / methods | `camelCase` | `loadConfig()` |
| Parameters | `snake_case` | `param_1` |
| Member variables | `m_` prefix + `snake_case` | `m_value_1` |
| Static variables | `s_` prefix + `snake_case` | `s_value_2` |
| Enum types | `PascalCase` | `OrderType` |
| Enum values | `PascalCase` | `Market` |

Use `const` or `constexpr` in the type/declaration to show constness; do not
add a separate naming prefix for constant members or static constants.

## Classes

Order class sections as `public`, then `protected`, then `private`.

Prefer keeping data members private unless the type is a simple data container.

```cpp
class OrderBook
{
public:
    void addOrder(Order const& order);

protected:
    void rebuildIndex();

private:
    int m_order_count;
};
```

## Functions

Use `Type const&` for read-only parameters that are expensive to copy.

```cpp
void setName(std::string const& name);
void addOrder(Order const& order);
```

Keep cheap scalar values passed by value.

```cpp
void setCount(int count);
```

## `auto`

Use `auto` only when the explicit type is very long, noisy, or not relevant to
understanding the code.

Prefer explicit types when they improve readability.

```cpp
int count = 0;
std::string name = "market";
```

Use `auto` when the type would distract from the intent.

```cpp
auto it = orders.find(order_id);
auto result = makeComplexResult();
```

Do not use `auto` just to avoid writing a simple type.

```cpp
// Avoid
auto count = 0;

// Prefer
int count = 0;
```

## Enums

Use scoped enums with `enum class`.

```cpp
enum class OrderType
{
    Market,
    Limit
};
```

## Comments

Use comments to explain intent, constraints, or non-obvious behavior. Prefer
short `//` comments. Use block comments only when a larger explanation is truly
needed.

## Example

```cpp
class PascalCase
{
public:
    void pascalFunction(std::string const& param_1);

protected:
    void protectedFunction();

private:
    int m_value_1 = 0;
    int const m_value_2 = 0;
    static int s_value_2;
    static int const s_value_3 = 0;
};
```

## Notes

- Prefer readable names over abbreviations.
- Keep public, protected, and private sections explicit when a class has more
  than trivial data.
- Do not rely on formatting by hand; let `.clang-format` keep spacing, braces,
  and alignment consistent.
