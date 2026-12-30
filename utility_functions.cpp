#include "utility_functions.h"

#include <cctype>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

bool getNumber(const std::string& prompt, double& number) {
    std::string input;

    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, input)) {
            return false;
        }

        std::istringstream parser(input);
        char extraCharacter;
        if (parser >> number && !(parser >> extraCharacter) &&
            std::isfinite(number)) {
            return true;
        }

        std::cout << "Please enter a valid number.\n";
    }
}

}  // namespace

void temperatureConverter() {
    std::cout << "\n===== TEMPERATURE CONVERTER =====\n"
              << "Convert a temperature between Celsius, Fahrenheit, and Kelvin.\n";

    double temperature;
    if (!getNumber("Enter the temperature: ", temperature)) {
        return;
    }

    std::string unit;
    while (true) {
        std::cout << "Enter its unit (C, F, or K): ";
        if (!std::getline(std::cin, unit)) {
            return;
        }

        if (unit.length() == 1) {
            unit[0] = static_cast<char>(
                std::toupper(static_cast<unsigned char>(unit[0])));
            if (unit == "C" || unit == "F" || unit == "K") {
                break;
            }
        }

        std::cout << "Please enter C, F, or K.\n";
    }

    double celsius = temperature;
    if (unit == "F") {
        celsius = (temperature - 32.0) * 5.0 / 9.0;
    } else if (unit == "K") {
        celsius = temperature - 273.15;
    }

    if (celsius < -273.15) {
        std::cout << "Temperature cannot be below absolute zero.\n";
        return;
    }

    const double fahrenheit = celsius * 9.0 / 5.0 + 32.0;
    const double kelvin = celsius + 273.15;

    std::cout << std::fixed << std::setprecision(2)
              << "Celsius:    " << celsius << " C\n"
              << "Fahrenheit: " << fahrenheit << " F\n"
              << "Kelvin:     " << kelvin << " K\n";
}

void basicCalculator() {
    std::cout << "\n===== BASIC CALCULATOR =====\n";

    double firstNumber;
    if (!getNumber("Enter the first number: ", firstNumber)) {
        return;
    }

    double secondNumber;
    if (!getNumber("Enter the second number: ", secondNumber)) {
        return;
    }

    std::string operation;
    while (true) {
        std::cout << "Enter an operation (+, -, *, /): ";
        if (!std::getline(std::cin, operation)) {
            return;
        }

        if (operation == "+" || operation == "-" ||
            operation == "*" || operation == "/") {
            break;
        }

        std::cout << "Please enter +, -, *, or /.\n";
    }

    double result;
    if (operation == "+") {
        result = firstNumber + secondNumber;
    } else if (operation == "-") {
        result = firstNumber - secondNumber;
    } else if (operation == "*") {
        result = firstNumber * secondNumber;
    } else {
        if (secondNumber == 0.0) {
            std::cout << "Cannot divide by zero.\n";
            return;
        }
        result = firstNumber / secondNumber;
    }

    std::cout << "Result: " << result << '\n';
}

void textAnalyzer() {
    std::cout << "\n===== TEXT ANALYZER =====\n"
              << "Enter your text one line at a time. Enter a blank line to finish.\n";

    std::string line;
    std::size_t wordCount = 0;
    std::size_t characterCount = 0;
    std::size_t charactersWithoutSpaces = 0;
    std::size_t lineCount = 0;

    while (std::getline(std::cin, line) && !line.empty()) {
        ++lineCount;
        characterCount += line.length();

        for (char character : line) {
            if (!std::isspace(static_cast<unsigned char>(character))) {
                ++charactersWithoutSpaces;
            }
        }

        std::istringstream words(line);
        std::string word;
        while (words >> word) {
            ++wordCount;
        }
    }

    std::cout << "Words: " << wordCount << '\n'
              << "Characters (including spaces): " << characterCount << '\n'
              << "Characters (excluding spaces): " << charactersWithoutSpaces
              << '\n'
              << "Lines: " << lineCount << '\n';
}

void simpleInterestCalculator() {
    std::cout << "\n===== SIMPLE INTEREST CALCULATOR =====\n"
              << "Interest = principal x rate x time / 100\n";

    double principal;
    if (!getNumber("Enter the principal amount: ", principal)) {
        return;
    }

    double rate;
    if (!getNumber("Enter the annual interest rate (%): ", rate)) {
        return;
    }

    double years;
    if (!getNumber("Enter the time in years: ", years)) {
        return;
    }

    if (principal < 0.0 || rate < 0.0 || years < 0.0) {
        std::cout << "The amount, rate, and time cannot be negative.\n";
        return;
    }

    const double interest = principal * rate * years / 100.0;
    std::cout << std::fixed << std::setprecision(2)
              << "Simple interest: " << interest << '\n'
              << "Total amount: " << principal + interest << '\n';
}
