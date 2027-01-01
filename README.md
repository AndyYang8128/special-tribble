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
This cross-platform sorting program reads integers from the terminal and displays them in ascending or descending order. It asks the user to choose a sort direction, enter the number of integers, and then provide exactly that many integers on one line.

The program validates the requested count and entered values, accepts `long long` integers, and uses C++'s standard sorting algorithm. It supports Windows and Unix-like systems. Enter `c` to clear the screen or `e` to exit.

### Build and run
```bash
g++ root_cross_platform_sort.cpp -o root_cross_platform_sort
./root_cross_platform_sort
```
