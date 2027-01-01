#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void printTitle() {
    std::cout << "Base converter (enter a number, source base, and target base; bases range from 2 to 16; enter c to clear, enter e to exit; result letters are uppercase)\n";
}

std::string convert(long long value, int base) {
    const std::string digits = "0123456789ABCDEF";
    if (value == 0) {
        return "0";
    }

    bool negative = value < 0;
    unsigned long long magnitude;
    if (negative) {
        magnitude = static_cast<unsigned long long>(-(value + 1));
        ++magnitude;
    } else {
        magnitude = static_cast<unsigned long long>(value);
    }

    std::string result;
    while (magnitude > 0) {
        result.push_back(digits[magnitude % static_cast<unsigned long long>(base)]);
        magnitude /= static_cast<unsigned long long>(base);
    }
    if (negative) {
        result.push_back('-');
    }
    for (std::size_t left = 0, right = result.size() - 1; left < right; ++left, --right) {
        std::swap(result[left], result[right]);
    }
    return result;
}

int main() {
    printTitle();

    for (;;) {
        std::cout << "Enter the number to convert: ";
        std::string numberText;
        if (!std::getline(std::cin, numberText)) {
            return 0;
        }
        if (numberText == "c") {
            clearScreen();
            printTitle();
            continue;
        }
        if (numberText == "e") {
            std::cout << "Program exited.\n";
            break;
        }

        std::cout << "Enter the source base: ";
        std::string sourceText;
        if (!std::getline(std::cin, sourceText)) {
            return 0;
        }
        if (sourceText == "c") {
            clearScreen();
            printTitle();
            continue;
        }
        if (sourceText == "e") {
            std::cout << "Program exited.\n";
            break;
        }

        std::cout << "Enter the target base: ";
        std::string targetText;
        if (!std::getline(std::cin, targetText)) {
            return 0;
        }
        if (targetText == "c") {
            clearScreen();
            printTitle();
            continue;
        }
        if (targetText == "e") {
            std::cout << "Program exited.\n";
            break;
        }

        int sourceBase;
        int targetBase;
        std::istringstream sourceInput(sourceText);
        std::istringstream targetInput(targetText);
        std::string extra;
        if (!(sourceInput >> sourceBase) || (sourceInput >> extra) ||
            !(targetInput >> targetBase) || (targetInput >> extra)) {
            std::cout << "Invalid input. Bases must be integers from 2 to 16.\n";
            continue;
        }
        if (sourceBase < 2 || sourceBase > 16 || targetBase < 2 || targetBase > 16) {
            std::cout << "Invalid input. Bases must be from 2 to 16.\n";
            continue;
        }

        try {
            std::size_t parsedCharacters = 0;
            long long value = std::stoll(numberText, &parsedCharacters, sourceBase);
            if (parsedCharacters != numberText.size()) {
                std::cout << "Invalid input. Enter a valid number in the specified base.\n";
                continue;
            }

            std::cout << "Converted result: " << convert(value, targetBase) << '\n';
        } catch (const std::invalid_argument&) {
            std::cout << "Invalid input. Enter a valid number in the specified base.\n";
        } catch (const std::out_of_range&) {
            std::cout << "Out of range. Please try again.\n";
        }
    }

    return 0;
}