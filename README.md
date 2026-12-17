# Competitive Programming Archive

A topic-organized archive of competitive programming solutions and reusable code snippets.

## Layout

- Topic folders such as `Greedy/`, `Dynamic Programming/`, and `Number Theory/` contain problem solutions.
- `Templates/Cpp/` contains reusable C++ snippets, boilerplate, and local debug helpers.
- `Templates/Java/` contains Java templates.

Solution files are generally kept as individual submissions. Check a file's header for its problem link, approach, and complexity when available.

For example, [Gadgets for Dollars and Pounds](Greedy/Gadgets%20for%20Dollars%20and%20Pounds.cpp) is a greedy and binary search solution to [Codeforces 609D](https://codeforces.com/contest/609/problem/D).

## Compiling a C++ solution

Compile one solution at a time with GNU C++17:

```sh
g++ -std=gnu++17 -O2 -I Templates/Cpp "Greedy/Gadgets for Dollars and Pounds.cpp" -o solution
./solution < input.txt
```

Older submissions that use debug macros can find `debugTemplate.h` through the include path above. Some files may reference additional local helpers that are not in this archive; define `ONLINE_JUDGE` to disable judge-only debug includes when appropriate.

## Using templates

Files in `Templates/Cpp/` are reusable snippets; many are not standalone programs. Some expect common aliases, constants, or global arrays from the solution that includes them, so review and adapt those dependencies before use.

`Templates/Cpp/lca.cpp` contains two alternative implementations with overlapping declarations. Use one implementation at a time.
