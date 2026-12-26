// Made by Copilot
#include <algorithm>
#include <cctype>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>

class RawMode {
public:
    RawMode() {
        if (tcgetattr(STDIN_FILENO, &original_) == 0) {
            termios raw = original_;
            raw.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
            raw.c_cc[VMIN] = 1;
            raw.c_cc[VTIME] = 0;
            active_ = tcsetattr(STDIN_FILENO, TCSANOW, &raw) == 0;
        }
    }

    ~RawMode() {
        if (active_) tcsetattr(STDIN_FILENO, TCSANOW, &original_);
    }

    bool active() const { return active_; }

private:
    termios original_{};
    bool active_ = false;
};
#endif

bool shouldExit = false;
bool shouldRestart = false;

int readKey() {
#ifdef _WIN32
    return _getch();
#else
    char ch;
    return read(STDIN_FILENO, &ch, 1) == 1
        ? static_cast<unsigned char>(ch)
        : -1;
#endif
}

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::cout << "\033[2J\033[H";
#endif
}

void printInstructions() {
    std::cout << "Sorting program: enter c to clear the screen, or enter e to exit.\n";
}

bool readLine(const std::string& prompt, std::string& text) {
    text.clear();
    std::cout << prompt << std::flush;

#ifndef _WIN32
    RawMode rawMode;
    if (!rawMode.active()) {
        std::cerr << "\nUnable to read terminal input.\n";
        shouldExit = true;
        return false;
    }
#endif

    while (true) {
        int key = readKey();
        if (key < 0) return false;

        if (key == '\r' || key == '\n') {
            std::cout << '\n';
            if (text == "e" || text == "E") {
                shouldExit = true;
                return false;
            }
            if (text == "c" || text == "C") {
                clearScreen();
                printInstructions();
                shouldRestart = true;
                return false;
            }
            return true;
        } else if ((key == 8 || key == 127) && !text.empty()) {
            text.pop_back();
            std::cout << "\b \b" << std::flush;
        } else if (key >= 0 && std::isprint(static_cast<unsigned char>(key))) {
            text += static_cast<char>(key);
            std::cout << static_cast<char>(key) << std::flush;
        }
    }
}

template <typename T>
bool readValue(const std::string& prompt, T& value) {
    while (!shouldExit) {
        std::string line;
        if (!readLine(prompt, line)) return false;

        std::istringstream input(line);
        T parsed;
        char extra;
        if ((input >> parsed) && !(input >> extra)) {
            value = parsed;
            return true;
        }
        std::cout << "Invalid input. Please try again.\n";
    }
    return false;
}

int main() {

    printInstructions();
main_loop:
    while (true) {
        int order;
        do {
            if (!readValue("Enter 1 for ascending or 2 for descending: ", order)) {
                if (shouldRestart) {
                    shouldRestart = false;
                    goto main_loop;
                }
                return 0;
            }
            if (order != 1 && order != 2) std::cout << "Enter 1 or 2.\n";
        } while (order != 1 && order != 2);

        int count;
        do {
            if (!readValue("Enter the number of integers: ", count)) {
                if (shouldRestart) {
                    shouldRestart = false;
                    goto main_loop;
                }
                return 0;
            }
            if (count <= 0) std::cout << "The count must be greater than 0.\n";
        } while (count <= 0);

        std::vector<long long> numbers;
        while (true) {
            std::string line;
            if (!readLine("Enter " + std::to_string(count) +
                          " integers on one line (separated by spaces): ", line)) {
                if (shouldRestart) {
                    shouldRestart = false;
                    goto main_loop;
                }
                return 0;
            }

            std::istringstream input(line);
            std::vector<long long> parsed;
            long long number;
            while (input >> number) parsed.push_back(number);

            if (static_cast<int>(parsed.size()) > count) {
                std::cout << "You entered " << parsed.size()
                          << " integers, which exceeds the requested count of " << count << ".\n";
                continue;
            }
            if (!input.eof() || static_cast<int>(parsed.size()) != count) {
                std::cout << "Invalid input. Please enter exactly " << count
                          << " integers.\n";
                continue;
            }
            numbers.swap(parsed);
            break;
        }

        if (order == 1) {
            std::sort(numbers.begin(), numbers.end());
        } else {
            std::sort(numbers.begin(), numbers.end(), std::greater<long long>());
        }

        std::cout << "Sorted result:";
        for (long long number : numbers) std::cout << ' ' << number;
        std::cout << "\n\n";
    }
}
