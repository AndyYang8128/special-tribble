# special-tribble
I made up the name randomly. Really.
Back to the main topic, I am about to introduce my documents.
# Code
Although programs can vary in countless ways, they all have main functions:
* Enter c to clear the screen.
* Enter e to exit the program.

All the files in this repo can run on any system.

All the code is generated with the help of Copilot.
## even_odd_number_check.cpp
This is an even-odd number checker.
### Function
You can enter an integer, and the program will determine whether it's odd or even, then give you the result, repeating over and over.
For example:

> Odd/even number checker (enter c to clear the screen, enter e to exit)
>
> Enter an integer:67
>
> 67 is odd.
>
> Enter an integer:
>
> ...

When an invalid number is entered, the program will prompt:Out of range. Please try again.
For example:

> Odd/even number checker (enter c to clear the screen, enter e to exit)
>
> 
> Enter an integer:999999999999999999999999999999999999999999999999999999999999999999999
>
> Out of range. Please try again.
>
> Enter an integer:
>
> ...

When the input is invalid, the program will output:Invalid input. Enter an integer, c to clear the screen, or e to exit.
For example:

> Odd/even number checker (enter c to clear the screen, enter e to exit)
>
> Enter an integer:abc123
>
> Invalid input. Enter an integer, c to clear the screen, or e to exit.
>
> Enter an integer:
>
> ...

Note: Although there is 

> cout << "Invalid input. Please try again."; 

in the code, it usually won’t get triggered unless you deliberately trigger it.

# even_odd_number_check

## root_cross_platform_sort.cpp
`root_cross_platform_sort.cpp` is an interactive, cross-platform integer sorting utility written in C++. It runs in a terminal and guides the user through selecting a sort order, specifying the number of values to sort, and entering those values as a space-separated list.

The program supports two sorting modes:

- Ascending order: values are arranged from the smallest to the largest.
- Descending order: values are arranged from the largest to the smallest.

It uses `std::sort` from the C++ standard library, with `std::greater<long long>` selected for descending order. The input values are stored in a `std::vector<long long>`, allowing signed 64-bit integers and preserving their original numeric precision during sorting.

The program includes several validation and input-handling features:

- The sort mode must be `1` for ascending or `2` for descending.
- The number of integers must be greater than zero.
- The requested count is validated before values are collected.
- Exactly the requested number of integers must be entered on one line.
- Values must be separated by spaces.
- Extra values, missing values, malformed values, and partially valid input are rejected with a retry prompt.
- Numeric values are parsed through `std::istringstream`, and excess input characters are detected for scalar prompts.
- The sorted result is printed on a single line prefixed by `Sorted result:`.
- After a result is displayed, the program continues to accept another sorting request in a loop.

The terminal input implementation is designed to work on both Windows and Unix-like systems. On Windows, it uses `_getch()` from `<conio.h>` for character-by-character input. On Unix-like systems, it uses `read()` and temporarily switches the terminal to raw mode with `termios`, then restores the original terminal settings when input handling finishes. Input is echoed as it is typed, and backspace is supported to remove characters already entered.

The program relies only on standard C++ facilities and platform terminal APIs. No third-party libraries are required.

### Build and run
```bash
g++ root_cross_platform_sort.cpp -o root_cross_platform_sort
./root_cross_platform_sort
```
