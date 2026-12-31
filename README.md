# Cylph

A NumPy-like library for C: arrays, matrices, vectorized operations and
broadcasting. One call acts on the whole array, memory is managed for you.

## Why Cylph

Writing numerical code in C usually means writing many loops and managing
`malloc` and `free` by hand. Cylph gives C the convenience of NumPy: you
create an array, you apply an operation on the whole array in one call,
and the memory is handled for you.

## Features

All elements are of type `double`.

| Feature | Functions | NumPy equivalent |
|---|---|---|
| Creating arrays | `array_create`, `array_linspace` | `np.zeros(3)`, `np.linspace(0, 1, 5)` |
| Arrays that grow by themselves | `array_append`, `array_remove`, `array_concat` | `np.append`, `np.delete`, `np.concatenate` |
| Operations between two arrays | `array_add`, `array_subtract`, `array_multiply`, `array_divide` | `a + b` |
| Operations with a number | `array_add_scalar`, `array_subtract_scalar`, ... | `a + 4` |
| Reductions | `array_sum`, `array_mean`, `array_min`, `array_max` | `a.sum()` |
| Matrices | `matrix_create`, `matrix_get`, `matrix_set` | `np.zeros((2, 3))` |
| Operations between two matrices | `matrix_add`, `matrix_subtract`, `matrix_multiply`, `matrix_divide` | `a + b` |
| Reductions along an axis | `matrix_sum_axis`, `matrix_mean_axis` | `m.sum(axis=0)` |
| Transpose and matrix product | `matrix_transpose`, `matrix_matmul` | `m.T`, `a @ b` |
| Broadcasting a row over a matrix | `matrix_add_row`, `matrix_subtract_row`, ... | `m + row` |
| Printing | `array_print` | `print(a)` |

You never call `malloc` or `realloc`. Each object you create is released
with one call: `array_free` or `matrix_free`.

Every function is documented in [`include/cylph.h`](include/cylph.h).

## Usage

```c
#include "cylph.h"

int main(void) {
    Array* a = array_create(0);
    array_append(a, 1.0);
    array_append(a, 2.5);
    array_append(a, 3.0);

    Array* b = array_add_scalar(a, 4.0);
    array_print(b); /* [5, 6.5, 7] */

    array_free(b);
    array_free(a);
    return 0;
}
```

Functions that create an object return `NULL` on failure, for example when
the lengths differ. This short example does not check it, a real program
should.

A longer example, with matrices and broadcasting, is in
[`examples/demo.c`](examples/demo.c). After building, run it with:

```sh
./build/examples/demo
```

On Windows, the program is `build\examples\demo.exe`, or
`build\examples\Debug\demo.exe` with Visual Studio.

## Installation

### Let CMake download it

The simplest way. In the `CMakeLists.txt` of your project:

```cmake
include(FetchContent)
FetchContent_Declare(
    cylph
    GIT_REPOSITORY https://github.com/Sakithyan/cylph.git
    GIT_TAG        v0.1.0
)
FetchContent_MakeAvailable(cylph)

target_link_libraries(my_program PRIVATE cylph::cylph)
```

### Install it on your computer

From the root of this repository:

```sh
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCYLPH_BUILD_TESTS=OFF
cmake --build build --config Release
cmake --install build --config Release --prefix /path/to/cylph
```

Then, in the `CMakeLists.txt` of your project:

```cmake
find_package(cylph 0.1 REQUIRED)
target_link_libraries(my_program PRIVATE cylph::cylph)
```

Tell CMake where Cylph is when you configure your project:

```sh
cmake -B build -DCMAKE_PREFIX_PATH=/path/to/cylph
```

[`examples/installed`](examples/installed) is a complete project that does this.

### Download an archive

Each [release](https://github.com/Sakithyan/cylph/releases) provides Cylph
already compiled, for Linux and for Windows. Extract the archive, then use
`find_package` as above, with `CMAKE_PREFIX_PATH` set to the extracted folder.

The Windows archive is built with Visual Studio and does not work with MinGW.
With MinGW, use `FetchContent` instead.

## Build

Requirements:

- CMake 3.20 or newer
- A C11 compiler (GCC, Clang or MSVC)
- Git (CMake uses it to download the [Unity](https://github.com/ThrowTheSwitch/Unity)
  test framework during configuration)

From the root of the repository:

```sh
cmake -B build
cmake --build build
```

This builds the `cylph` library, the tests and the example in the `build/`
directory.

With a multi-configuration generator such as Visual Studio, also give the
configuration:

```sh
cmake --build build --config Debug
```

## Running the tests

After building:

```sh
ctest --test-dir build --output-on-failure
```

With a multi-configuration generator, add `-C Debug`:

```sh
ctest --test-dir build -C Debug --output-on-failure
```

Tests are written with Unity and live next to the code they check, in
`src/<module>/tests/` (for example `src/core/tests/test_core.c`). Each
module registers its tests with CTest in its own `src/<module>/CMakeLists.txt`.
The same commands run in the CI on every pull request (Ubuntu and Windows).
The CI also runs the tests on Ubuntu under AddressSanitizer and
UndefinedBehaviorSanitizer (`-fsanitize=address,undefined`) to catch memory
leaks, out-of-bounds accesses and undefined behaviour, since Cylph manages
its memory by hand.

## Contributing

1. Pick an open issue and assign yourself.
2. Create a branch following the convention `type/N-short-description`
   (where `N` is the issue number).
3. Write the code and the tests in small, focused commits.
4. Open a pull request with a clear description and `Closes #N` in the
   body.
5. Wait for a review from another team member before merging.

## License

MIT. See the `LICENSE` file.
