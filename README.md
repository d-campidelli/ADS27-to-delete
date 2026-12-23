# ADS27_Group18_tree_Treap

Repository for the "Algorithmic Heritage Initiative" project, developed by Group 18 for the Algorithms and Data Structures course.

A C++20 implementation of the **treap**, the randomized search tree presented by C. R. Aragon and R. G. Seidel in "Randomized Search Trees" (FOCS 1989). History, pseudocode and analysis are in [REPORT.md](REPORT.md).

## Group members

| Name | Student ID |
|---|---|
| Dante Campidelli | 262990 |
| Silvia Ianni | 260980 |
| Filippo Nassini | 261959 |


## Requirements

- g++ 12 or newer
- CMake 3.20 or newer (optional, see below)
- a linux enviroment

> while it could be built on windows with MinGW, by default the AddressSanitizer (`libasan`) library needed in tests is missing


## Build and run

All commands are run from the repository folder.

### With CMake

```sh
cmake -S . -B build
cmake --build build
```

the binaries are inside /build

```sh
./build/treap_test
./build/treap_bench
```

### or build it with g++ only

```sh
g++ -std=c++20 -O2 -Wall -Wextra -Werror -fsanitize=address -Isrc tests/test.cpp src/treap.cpp -o treap_test
g++ -std=c++20 -O2 -Wall -Wextra -Werror -Isrc bench/bench.cpp src/treap.cpp -o treap_bench
```

## Files

| File | Content |
|---|---|
| `src/metrics.hpp` | official course header (not modified) |
| `src/treap.hpp` | `Node` and the `SearchTree` class |
| `src/treap.cpp` | the treap implementation |
| `tests/test.cpp` | correctness tests |
| `bench/bench.cpp` | benchmark |
| `CMakeLists.txt` | build configuration |
| `REPORT.md` | the report |


## Expected output

TODO: when the tests and the benchmark are written.

## Work division

| Part | Who |
|---|---|
| History, reconstruction, pseudocode and legacy, final report | Dante Campidelli |
| Implementation, metrics, build and README | Filippo Nassini |
| Tests, benchmark, complexity analysis and experiments | Silvia Ianni |
