# agv-pathplanner

![CI](https://github.com/<github-user>/agv-pathplanner/actions/workflows/ci.yml/badge.svg)

Path planning for automated guided vehicles (AGV / FTS) on a warehouse grid, written in modern C++20.

The goal of the project is a small but production-style codebase: clear module boundaries,
CMake presets, warnings-as-errors on GCC, Clang and MSVC, sanitizers and automated tests in CI.

```
S***************************
.##.####.####.####.####.###*
.##.####.####.####.####.###*
...........................*
.##.####.####.####.####.###*
.##.####.####.####.####.###*
...........................*
.##.####.####.####.####.###*
.##.####.####.####.####.###G

path length: 35 steps
```

## Features

- Occupancy grid with an ASCII map format (`.` free, `#` blocked, `S` start, `G` goal)
- A* search on a 4-connected grid (Manhattan heuristic, stale-entry skipping, tie-breaking on g)
- Command line tool `agv_plan` that prints the planned route
- Unit tests with GoogleTest, plus an end-to-end CLI test via CTest

## Build

Requirements: CMake ≥ 3.21 and a C++20 compiler (GCC ≥ 11, Clang ≥ 14, MSVC 2022).

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug

./build/debug/agv_plan maps/warehouse.txt          # Linux/macOS
.\build\debug\Debug\agv_plan.exe maps\warehouse.txt # Windows (Visual Studio generator)
```

| Preset        | Purpose                                         |
|---------------|-------------------------------------------------|
| `debug`       | Local development                               |
| `release`     | Optimised build                                 |
| `ci`          | Warnings as errors (used on all CI platforms)   |
| `ci-sanitize` | `ci` + AddressSanitizer / UBSan (GCC, Clang)    |

GoogleTest is taken from the system if installed, otherwise a pinned release (v1.15.2) is fetched.

## Continuous integration

GitHub Actions builds and tests every push and pull request on

- Ubuntu / GCC with ASan + UBSan
- Ubuntu / Clang
- Windows / MSVC

and checks formatting with `clang-format`.

## Project layout

```
include/agv/   public headers (grid, A*, rendering)
src/           library implementation (agv::core)
app/           command line tool
tests/         GoogleTest unit tests + CLI smoke test
maps/          example warehouse maps
cmake/         warning and sanitizer helpers
```

## Design notes

- **Library first:** all logic lives in `agv::core`; the CLI is a thin wrapper, so the planner can be
  embedded in a vehicle controller or a fleet manager.
- **No exceptions on the hot path:** `findPath` returns `std::optional<Path>`; exceptions are only
  used for programming errors (invalid grid size, out-of-range writes).
- **Flat storage:** grid and search state are contiguous vectors indexed by cell, no per-node
  allocation.

## Roadmap

- [ ] Multi-vehicle coordination: prioritized planning with a space-time reservation table
- [ ] Wait actions and vertex/edge conflict detection between vehicles
- [ ] Benchmark (Google Benchmark) on larger generated maps
- [ ] Qt visualisation of vehicles moving through the warehouse

## License

MIT
