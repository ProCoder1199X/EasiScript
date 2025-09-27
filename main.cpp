/**
 * @file main.cpp
 * @brief Entry point for the EasiScript Interactive Terminal.
 *
 * Usage:
 *   - Build the project using a C++17-compatible compiler.
 *   - Run the executable. You will see a prompt for EasiScript commands.
 *   - Type your EasiScript code and press Enter to execute.
 *   - Type 'exit' to quit the terminal.
 *
 * @copyright 2025 PulsewaveSoftware
 * @license MIT
 * @section usage Usage
 *   This is the main entry point for the EasiScript interpreter. Run this file to start the REPL.
 */
#include <iostream>
#include <string>
#include <memory>
#include "parser.h"
#include "interpreter.h"

int main() {
    std::cout << "EasiScript Interactive Terminal Developed by PulsewaveSoftware" << std::endl;
    std::cout << "Type your EasiScript code below. Type 'exit' to quit." << std::endl;

    std::string input;

    while (true) {
        std::cout << "> ";  // Prompt symbol
        std::getline(std::cin, input);  // Read user input

        if (input == "exit") {
            break;  // Exit the loop if user types 'exit'
        }

        // Create Parser instance with the user input
        Parser parser(input);
        std::shared_ptr<ASTNode> root = parser.parse();

        // If parsing fails, handle it
        if (!root) {
            std::cerr << "Parsing error. Please check your syntax." << std::endl;
            continue; // Go back to the beginning of the loop
        }

        // Create Interpreter instance and interpret the AST
        Interpreter interpreter;
        interpreter.interpret(root);  // Pass the AST root to interpret method
    }

    std::cout << "Exiting EasiScript Interactive Terminal. Goodbye!" << std::endl;
    return 0;
}
