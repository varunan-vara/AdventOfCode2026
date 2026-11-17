# Advent of Code 2026

Solutions in C++17, using [AoCUtils](https://github.com/varunan-vara/AdventofCodeTemplate), pinned
to `v1.0.0` in `CMakeLists.txt`. Needs `cmake` (3.19+) and a C++17 compiler. The first configure
fetches the library, so it needs network access.

```
cmake -B build                           # configure
cmake --build build --target Day01       # build
./build/Day01                            # run (or: cmake --build build --target run_Day01)
./build/Day01 --part 2 -v                # only part 2, with visualization
./build/Day01 --bench                    # benchmark
```

New day: `mkdir Challenges/Day02` and reconfigure. `Day02.cpp` and `input.txt` are generated from
the template. Paste the puzzle input into `input.txt` (git-ignored).
