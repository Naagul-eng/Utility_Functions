#include <iostream>
#include <sstream>
#include <string>

#include "utility_functions.h"

int main() {
    bool running = true;

    while (running) {
        std::cout << "\n===== UTILITY PROGRAM MENU =====\n"
                  << "1. Temperature converter\n"
                  << "2. Basic calculator\n"
                  << "3. Text analyzer\n"
                  << "4. Simple interest calculator\n"
                  << "5. Exit\n"
                  << "Enter your choice (1-5): ";

        std::string input;
        if (!std::getline(std::cin, input)) {
            break;
        }

        int choice;
        char extraCharacter;
        std::istringstream parser(input);
        if (!(parser >> choice) || (parser >> extraCharacter) ||
            choice < 1 || choice > 5) {
            std::cout << "Invalid input. Please enter a number from 1 to 5.\n";
            continue;
        }

        switch (choice) {
            case 1:
                temperatureConverter();
                break;
            case 2:
                basicCalculator();
                break;
            case 3:
                textAnalyzer();
                break;
            case 4:
                simpleInterestCalculator();
                break;
            case 5:
                running = false;
                break;
            default:
                std::cout << "Invalid choice. Please select 1 to 5.\n";
        }
    }

    std::cout << "Thank you for using the utility program!\n";
    return 0;
}
