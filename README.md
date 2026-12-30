# How run 
Open Docker and run build_docker.py script.
```
python ./build_docker.py
```
Project can be build with cmake. 
Includes are under include folder.
Source files are udner src.
Black box test can be found under tests. 
Tests can be build and run with ctest.
Test cases written with google test.

## C++ style

This C++23 project adapts [NVIDIA CCCL formatting](https://github.com/NVIDIA/cccl/blob/main/.clang-format)
and [static analysis](https://github.com/NVIDIA/cccl/blob/main/.clang-tidy) for CPU exercises.
Use two spaces, a 120-column limit, and opening braces on their own lines.
The local [formatting](.clang-format) and [analysis](.clang-tidy) files define the rules.

| Identifier | Convention | Example |
| --- | --- | --- |
| Namespaces, functions, and methods | `snake_case` | `counter_total::counter_total_span` |
| Types and type aliases | `PascalCase` | `trace_times::Intervals` |
| Parameters, local variables, and public fields | `snake_case` | `xor_value` |
| Private and protected fields | `snake_case` with a trailing underscore | `ranges_` |
| Constexpr variables and macros | `UPPER_CASE` | `MAX_READING` |

The public API uses the new names directly. For example, call
`trace_times::trace_times_sorted(cpu, gpu)` or `rolling_p95::rolling_p95_nth_element(frames, w)`.
Header filenames remain unchanged.
