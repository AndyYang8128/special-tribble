# special-tribble

## Overview

special-tribble is a small, cross-platform C++ collection of interactive command-line utilities:

- A base converter that converts integers between bases 2 through 16 and displays the result with uppercase letters.
- An odd/even number checker that validates integer input and reports whether each entered value is odd or even.
- A sorting program that sorts a user-provided list of integers in ascending or descending order.

The utilities are written in standard C++ and use platform-specific terminal support only when necessary. They work on Windows and POSIX-compatible systems (including Linux and macOS), with Windows screen clearing via `cls`, POSIX screen clearing via terminal escape sequences, and POSIX raw-terminal input handling for responsive keyboard interaction.

## Base converter

`base_converter.cpp` converts an integer from a source base to a target base. Both bases must be between 2 and 16, and converted letters are printed in uppercase.

Features:

- Accepts signed integer values and validates the source-base notation before conversion.
- Supports bases 2 through 16, including hexadecimal input with digits `A` through `F`.
- Handles out-of-range values and malformed input with clear retry messages.
- Supports `c` to clear the screen and redisplay the title.
- Supports `e` to exit the program.

Example:

```text
Enter the number to convert: FF
Enter the source base: 16
Enter the target base: 10
Converted result: 255
```

## Odd/even number checker

`even_odd_number_check.cpp` repeatedly accepts integer values and determines their parity.

Features:

- Uses `long long` integers, with range checking through `std::stoll`.
- Rejects partial conversions, such as `12abc`, instead of accepting the beginning of a mixed input.
- Handles invalid, non-numeric input and values outside the supported range with clear retry messages.
- Supports `c` or `C` to clear the screen and redisplay the title.
- Supports `e` or `E` to exit the program.
- Repeats continuously until the user exits.

Example:

```text
Odd/even number checker (enter c to clear the screen, enter e to exit)
Enter an integer: 67
67 is odd.
Enter an integer: 42
42 is even.
```

## Integer sorting program

`root_cross_platform_sort.cpp` provides an interactive integer sorting utility.

Features:

- Lets the user choose ascending order (`1`) or descending order (`2`) before sorting.
- Accepts a positive number of integers to sort.
- Reads the requested integers from a single line, separated by spaces.
- Uses `long long` values and checks for malformed or non-numeric input.
- Verifies that the entered integer count matches the requested count.
- Rejects extra integers and prompts the user to enter the exact requested set again.
- Uses `std::sort` for ascending order and `std::sort` with `std::greater<long long>` for descending order.
- Supports `c` or `C` to clear the screen and restart the session.
- Supports `e` or `E` to exit.
- Includes backspace editing and interactive terminal input handling on Windows and POSIX systems.
- Reports terminal-input failures clearly on POSIX systems.
- Returns to the main workflow after sorting, allowing additional sorting operations.

Example:

```text
Enter 1 for ascending or 2 for descending: 1
Enter the number of integers: 5
Enter 5 integers on one line (separated by spaces): 42 -7 13 0 9
Sorted result: -7 0 9 13 42
```

## Building

Compile each utility with a C++ compiler that supports C++11 or newer. For example:

```bash
g++ base_converter.cpp -o base_converter
g++ even_odd_number_check.cpp -o even_odd_number_check
g++ root_cross_platform_sort.cpp -o root_cross_platform_sort
```

On Windows, the same source files can be compiled with a compatible C++ compiler such as MSVC or MinGW. The utilities use compile-time platform detection to select the appropriate terminal APIs.

## Input controls

- Enter `c` or `C` to clear the screen.
- Enter `e` or `E` to exit.
- Invalid input is rejected with a prompt to try again.

All source code in this repository was created with assistance from GitHub Copilot.
