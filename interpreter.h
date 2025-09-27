/**
 * @file interpreter.h
 * @brief Declaration of the Interpreter class for EasiScript.
 * @copyright 2025 PulsewaveSoftware
 * @license MIT
 * @section usage Usage
 *   Used internally by the EasiScript interpreter to execute AST nodes.
 */
#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "ASTNode.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include <functional>


/**
 * @class Interpreter
 * @brief Interprets and executes EasiScript AST nodes.
 */
class Interpreter {
public:
    /**
     * @brief Constructs an Interpreter instance.
     */
    Interpreter();

    /**
     * @brief Destructor for Interpreter.
     */
    ~Interpreter();

    /**
     * @brief Interprets the given AST root node.
     * @param root Pointer to the root ASTNode.
     */
    void interpret(const ASTNode* root);

private:
    std::unordered_map<std::string, int> variables; ///< Variable storage
    std::unordered_map<std::string, std::vector<ASTNode*>> functions; ///< Function definitions
};

    // Helper methods
    std::unordered_map<std::string, void (Interpreter::*)(const ASTNode*)> commandHandlers;


#endif // INTERPRETER_H
