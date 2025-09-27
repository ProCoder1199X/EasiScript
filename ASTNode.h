/**
 * @file ASTNode.h
 * @brief Defines the abstract syntax tree (AST) node types for EasiScript.
 * @copyright 2025 PulsewaveSoftware
 * @license MIT
 * @section usage Usage
 *   Used internally by the EasiScript interpreter to represent parsed code structure.
 */
#ifndef ASTNODE_H
#define ASTNODE_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>

// Define all keywords for the language
enum class Keyword {

    PRINT, DISPLAY, SAY, SHOW, SET, ASSIGN,
    SUM, ADD, SUBTRACT, TIMES, MULTIPLY, DIVIDE, MOD,
    INCREMENT, DECREMENT, AND, OR, NOT, EQUAL,
    GREATER, LESS, GREATER_OR_EQUAL, LESS_OR_EQUAL,
    IF, ELSE, ELIF, ENDIF, SWITCH, CASE, DEFAULT, ENDCASE,
    WHILE, FOR, LOOP, DO, UNTIL, BREAK, CONTINUE,
    FUNCTION, ENDFUNCTION, RETURN, CALL, DEF,
    LIST, APPEND, INSERT, REMOVE, POP, SLICE,
    LENGTH, INDEX, SORT, REVERSE, DICT, SET_KEY,
    GET_KEY, REMOVE_KEY, HAS_KEY, KEYS, VALUES, ITEMS,
    OPEN, READ, WRITE, CLOSE, DELETE, RENAME, EXISTS,
    INPUT, OUTPUT, READLINE, WRITELINE, CLEAR,
    TRY, EXCEPT, FINALLY, RAISE, ASSERT, SQRT,
    POW, ABS, MIN, MAX, ROUND, CEIL, FLOOR, RANDOM,
    CONCAT, SPLIT, REPLACE, SUBSTRING, UPPER, LOWER,
    STRIP, STARTSWITH, ENDSWITH, NOW, TODAY,
    TIMESTAMP, FORMAT_DATE, PARSE_DATE, SLEEP,
    EXECUTE, RUN, SHELL, EXIT, CLEAR_SCREEN, PAUSE,
    DEBUG, LOG, TRACE, INSPECT, PROFILE,
    CONNECT, DISCONNECT, SEND, RECEIVE, PING,
    THREAD, LOCK, UNLOCK, SIGNAL, WAIT, NOTIFY,
    DRAW, RENDER, UPDATE, SET_COLOR, SET_FONT,
    SHOW_MESSAGE, HIDE_MESSAGE, NOOP, ALIAS, DEFINE,
    INCLUDE, REQUIRE, IMPORT, EXPORT, NAMESPACE

};

// Variable storage
std::map<std::string, double> variableStorage;


// Base class for AST nodes
/**
 * @class ASTNode
 * @brief Abstract base class for all AST nodes in EasiScript.
 */
class ASTNode {
public:
    /**
     * @brief Interprets the command represented by this AST node.
     */
    virtual void interpretCommand() = 0; // Pure virtual function
    virtual ~ASTNode() = default;
};

// Node for PRINT command
class PrintNode : public ASTNode 
public:
    std::string data;

    PrintNode(const std::string& data) : ASTNode(Keyword::PRINT), data(data) {}

    void interpretCommand() override {
        std::cout << data << std::endl; // Print the data
    }
