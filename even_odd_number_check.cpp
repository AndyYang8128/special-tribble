// Made by Copilot
#include <iostream>
#include <limits>
#include <string>
#include <cstdlib>

void printTitle() {
    std::cout << "Odd/even number checker (enter c to clear the screen, enter e to exit)\n";
}

int main() {
    printTitle();
    for (;;) {
        std::string input;
        std::cout << "Enter an integer: ";
        if (!(std::cin >> input)) {
            std::cout << "Invalid input. Please try again.\n";
            return 0;
        }
        if (input == "c" || input == "C") {
#ifdef _WIN32
            std::system("cls");
#else
            std::system("clear");
#endif
            printTitle();
            continue;
        }
        if (input == "e" || input == "E") {
            std::cout << "Program exited.\n";
            break;
        }
        try {
            std::size_t parsedCharacters = 0; // Records the number of characters successfully converted to an integer.
            long long value = std::stoll(input, &parsedCharacters); // Attempts to convert the input string to a long long integer.
            if (parsedCharacters != input.size()) { // Rejects partial conversions such as "12abc".
                std::cout << "Invalid input. Enter an integer, c to clear the screen, or e to exit.\n";
                continue;
            }
            if (value % 2 == 0) {
                std::cout << value << " is even.\n";
            } else {
                std::cout << value << " is odd.\n";
            }
        } catch (const std::invalid_argument&) { // Handles input that is not a valid integer.
            std::cout << "Invalid input. Enter an integer, c to clear the screen, or e to exit.\n";
        } catch (const std::out_of_range&) { // Handles integers outside the range of long long.
            std::cout << "Out of range. Please try again.\n";
        }
    }
    return 0;
}
