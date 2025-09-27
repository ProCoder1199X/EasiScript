/**
 * @file interpreter.cpp
 * @brief Implementation of the Interpreter class for EasiScript.
 * @copyright 2025 PulsewaveSoftware
 * @license MIT
 * @section usage Usage
 *   Implements the execution logic for EasiScript AST nodes.
 */
#include "interpreter.h"
#include "ASTNode.h"
#include <iostream>
#include <stdexcept>
#include <unordered_map>
#include <string>
#include <algorithm>
#include <cctype>
#include <vector>
#include <sstream>
#include <filesystem>
#include <winsock2.h>       // For Windows networking
#include <ws2tcpip.h>      // For Windows networking
#include <zlib.h> 
#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#endif


// Constructor


Interpreter::~Interpreter() {
    // Initialize command handlers
    commandHandlers["PRINT"] = &Interpreter::interpretPrint;
    commandHandlers["DISPLAY"] = &Interpreter::interpretDisplay;
    commandHandlers["SAY"] = &Interpreter::interpretSay;
    commandHandlers["SHOW"] = &Interpreter::interpretShow;
    commandHandlers["SET"] = &Interpreter::interpretSet;
    commandHandlers["ASSIGN"] = &Interpreter::interpretAssign;
    commandHandlers["SUM"] = &Interpreter::interpretSum;
    commandHandlers["ADD"] = &Interpreter::interpretAdd;
    commandHandlers["SUBTRACT"] = &Interpreter::interpretSubtract;
    commandHandlers["TIMES"] = &Interpreter::interpretMultiply;
    commandHandlers["MULTIPLY"] = &Interpreter::interpretMultiply;
    commandHandlers["DIVIDE"] = &Interpreter::interpretDivide;
    commandHandlers["MOD"] = &Interpreter::interpretMod;
    commandHandlers["INCREMENT"] = &Interpreter::interpretIncrement;
    commandHandlers["DECREMENT"] = &Interpreter::interpretDecrement;
    commandHandlers["AND"] = &Interpreter::interpretAnd;
    commandHandlers["OR"] = &Interpreter::interpretOr;
    commandHandlers["NOT"] = &Interpreter::interpretNot;
    commandHandlers["EQUAL"] = &Interpreter::interpretEqual;
    commandHandlers["GREATER"] = &Interpreter::interpretGreater;
    commandHandlers["LESS"] = &Interpreter::interpretLess;
    commandHandlers["GREATER_OR_EQUAL"] = &Interpreter::interpretGreaterOrEqual;
    commandHandlers["LESS_OR_EQUAL"] = &Interpreter::interpretLessOrEqual;
    commandHandlers["IF"] = &Interpreter::interpretIf;
    commandHandlers["ELSE"] = &Interpreter::interpretElse;
    commandHandlers["ELIF"] = &Interpreter::interpretElif;
    commandHandlers["ENDIF"] = &Interpreter::interpretEndIf;
    commandHandlers["SWITCH"] = &Interpreter::interpretSwitch;
    commandHandlers["CASE"] = &Interpreter::interpretCase;
    commandHandlers["DEFAULT"] = &Interpreter::interpretDefault;
    commandHandlers["ENDCASE"] = &Interpreter::interpretEndCase;
    commandHandlers["WHILE"] = &Interpreter::interpretWhile;
    commandHandlers["FOR"] = &Interpreter::interpretFor;
    commandHandlers["LOOP"] = &Interpreter::interpretLoop;
    commandHandlers["DO"] = &Interpreter::interpretDo;
    commandHandlers["UNTIL"] = &Interpreter::interpretUntil;
    commandHandlers["BREAK"] = &Interpreter::interpretBreak;
    commandHandlers["CONTINUE"] = &Interpreter::interpretContinue;
    commandHandlers["FUNCTION"] = &Interpreter::interpretFunction;
    commandHandlers["ENDFUNCTION"] = &Interpreter::interpretEndFunction;
    commandHandlers["RETURN"] = &Interpreter::interpretReturn;
    commandHandlers["CALL"] = &Interpreter::interpretCall;
    commandHandlers["DEF"] = &Interpreter::interpretDef;
    commandHandlers["LIST"] = &Interpreter::interpretList;
    commandHandlers["APPEND"] = &Interpreter::interpretAppend;
    commandHandlers["INSERT"] = &Interpreter::interpretInsert;
    commandHandlers["REMOVE"] = &Interpreter::interpretRemove;
    commandHandlers["POP"] = &Interpreter::interpretPop;
    commandHandlers["SLICE"] = &Interpreter::interpretSlice;
    commandHandlers["LENGTH"] = &Interpreter::interpretLength;
    commandHandlers["INDEX"] = &Interpreter::interpretIndex;
    commandHandlers["SORT"] = &Interpreter::interpretSort;
    commandHandlers["REVERSE"] = &Interpreter::interpretReverse;
    commandHandlers["DICT"] = &Interpreter::interpretDict;
    commandHandlers["SET_KEY"] = &Interpreter::interpretSetKey;
    commandHandlers["GET_KEY"] = &Interpreter::interpretGetKey;
    commandHandlers["REMOVE_KEY"] = &Interpreter::interpretRemoveKey;
    commandHandlers["HAS_KEY"] = &Interpreter::interpretHasKey;
    commandHandlers["KEYS"] = &Interpreter::interpretKeys;
    commandHandlers["VALUES"] = &Interpreter::interpretValues;
    commandHandlers["ITEMS"] = &Interpreter::interpretItems;
    commandHandlers["OPEN"] = &Interpreter::interpretOpen;
    commandHandlers["READ"] = &Interpreter::interpretRead;
    commandHandlers["WRITE"] = &Interpreter::interpretWrite;
    commandHandlers["CLOSE"] = &Interpreter::interpretClose;
    commandHandlers["DELETE"] = &Interpreter::interpretDelete;
    commandHandlers["RENAME"] = &Interpreter::interpretRename;
    commandHandlers["EXISTS"] = &Interpreter::interpretExists;
    commandHandlers["INPUT"] = &Interpreter::interpretInput;
    commandHandlers["OUTPUT"] = &Interpreter::interpretOutput;
    commandHandlers["READLINE"] = &Interpreter::interpretReadLine;
    commandHandlers["WRITELINE"] = &Interpreter::interpretWriteLine;
    commandHandlers["CLEAR"] = &Interpreter::interpretClear;
    commandHandlers["TRY"] = &Interpreter::interpretTry;
    commandHandlers["EXCEPT"] = &Interpreter::interpretExcept;
    commandHandlers["FINALLY"] = &Interpreter::interpretFinally;
    commandHandlers["RAISE"] = &Interpreter::interpretRaise;
    commandHandlers["ASSERT"] = &Interpreter::interpretAssert;
    commandHandlers["SQRT"] = &Interpreter::interpretSqrt;
    commandHandlers["POW"] = &Interpreter::interpretPow;
    commandHandlers["ABS"] = &Interpreter::interpretAbs;
    commandHandlers["MIN"] = &Interpreter::interpretMin;
    commandHandlers["MAX"] = &Interpreter::interpretMax;
    commandHandlers["ROUND"] = &Interpreter::interpretRound;
    commandHandlers["CEIL"] = &Interpreter::interpretCeil;
    commandHandlers["FLOOR"] = &Interpreter::interpretFloor;
    commandHandlers["RANDOM"] = &Interpreter::interpretRandom;
    commandHandlers["CONCAT"] = &Interpreter::interpretConcat;
    commandHandlers["SPLIT"] = &Interpreter::interpretSplit;
    commandHandlers["REPLACE"] = &Interpreter::interpretReplace;
    commandHandlers["SUBSTRING"] = &Interpreter::interpretSubstring;
    commandHandlers["UPPER"] = &Interpreter::interpretUpper;
    commandHandlers["LOWER"] = &Interpreter::interpretLower;
    commandHandlers["STRIP"] = &Interpreter::interpretStrip;
    commandHandlers["STARTSWITH"] = &Interpreter::interpretStartsWith;
    commandHandlers["ENDSWITH"] = &Interpreter::interpretEndsWith;
    commandHandlers["NOW"] = &Interpreter::interpretNow;
    commandHandlers["TODAY"] = &Interpreter::interpretToday;
    commandHandlers["TIMESTAMP"] = &Interpreter::interpretTimestamp;
    commandHandlers["FORMAT_DATE"] = &Interpreter::interpretFormatDate;
    commandHandlers["PARSE_DATE"] = &Interpreter::interpretParseDate;
    commandHandlers["SLEEP"] = &Interpreter::interpretSleep;
    commandHandlers["EXECUTE"] = &Interpreter::interpretExecute;
    commandHandlers["RUN"] = &Interpreter::interpretRun;
    commandHandlers["SHELL"] = &Interpreter::interpretShell;
    commandHandlers["EXIT"] = &Interpreter::interpretExit;
    commandHandlers["CLEAR_SCREEN"] = &Interpreter::interpretClearScreen;
    commandHandlers["PAUSE"] = &Interpreter::interpretPause;
    commandHandlers["DEBUG"] = &Interpreter::interpretDebug;
    commandHandlers["LOG"] = &Interpreter::interpretLog;
    commandHandlers["TRACE"] = &Interpreter::interpretTrace;
    commandHandlers["INSPECT"] = &Interpreter::interpretInspect;
    commandHandlers["PROFILE"] = &Interpreter::interpretProfile;
    commandHandlers["CONNECT"] = &Interpreter::interpretConnect;
    commandHandlers["DISCONNECT"] = &Interpreter::interpretDisconnect;
    commandHandlers["SEND"] = &Interpreter::interpretSend;
    commandHandlers["RECEIVE"] = &Interpreter::interpretReceive;
    commandHandlers["PING"] = &Interpreter::interpretPing;
    commandHandlers["THREAD"] = &Interpreter::interpretThread;
    commandHandlers["LOCK"] = &Interpreter::interpretLock;
    commandHandlers["UNLOCK"] = &Interpreter::interpretUnlock;
    commandHandlers["SIGNAL"] = &Interpreter::interpretSignal;
    commandHandlers["WAIT"] = &Interpreter::interpretWait;
    commandHandlers["NOTIFY"] = &Interpreter::interpretNotify;
    commandHandlers["DRAW"] = &Interpreter::interpretDraw;
    commandHandlers["RENDER"] = &Interpreter::interpretRender;
    commandHandlers["UPDATE"] = &Interpreter::interpretUpdate;
    commandHandlers["PLAY"] = &Interpreter::interpretPlay;
    commandHandlers["STOP"] = &Interpreter::interpretStop;
    commandHandlers["VOLUME"] = &Interpreter::interpretVolume;
    commandHandlers["MUTE"] = &Interpreter::interpretMute;
    commandHandlers["UNMUTE"] = &Interpreter::interpretUnmute;
    commandHandlers["RECORD"] = &Interpreter::interpretRecord;
    commandHandlers["STOP_RECORDING"] = &Interpreter::interpretStopRecording;
    commandHandlers["SAVE"] = &Interpreter::interpretSave;
    commandHandlers["LOAD"] = &Interpreter::interpretLoad;
    commandHandlers["EXPORT"] = &Interpreter::interpretExport;
    commandHandlers["IMPORT"] = &Interpreter::interpretImport;
}

// Destructor

Interpreter::~Interpreter() {
    if (socket_fd != -1) {
        close(socket_fd);
    }
    // Cleanup other resources if needed
}
//   networking commands
// may work or not pleawe check

#pragma comment(lib, "Ws2_32.lib")

void initializeWinsock() {
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        std::cerr << "WSAStartup failed: " << result << std::endl;
        exit(1);
    }
}

void cleanupWinsock() {
    WSACleanup();
}

int main() {
    initializeWinsock();

    // Initialize the Interpreter
    Interpreter interpreter;

    // ... rest of the code ...

    cleanupWinsock();
    return 0;
}

// Interpretation methods for commands


// commands batch 1 (10)
         
// Prints the node value to the console
void Interpreter::interpretPrint(const std::shared_ptr<ASTNode>& node){

    if (node->hasChildren()) {                                                                   
        for (const auto& child : node->getChildren()) {
            std::cout << child->evaluate() << " ";  // Assuming evaluate() returns the value
        }
    } else {
        std::cout << node->evaluate();  // If no children, just print the node's value
    }
    std::cout << std::endl;  // End with a new line}
}

void Interpreter::interpretDisplay(const std::shared_ptr<ASTNode>& node) {
    // DISPLAY command logic: Similar to PRINT but without a newline
    if (node->hasChildren()) {
        for (const auto& child : node->getChildren()) {
            std::cout << child->evaluate() << " ";  // Evaluate and display
        }
    } else {
        std::cout << node->evaluate();  // Display node value
    }
    // No newline at the end
}

void Interpreter::interpretSay(const std::shared_ptr<ASTNode>& node) {
    // SAY command logic: Simulates a spoken message (text output here)
    std::cout << node->evaluate() << std::endl;
}

void Interpreter::interpretShow(const std::shared_ptr<ASTNode>& node) {
    // SHOW command logic: Displays a message in a special format
    std::cout << ">> " << node->evaluate() << std::endl;  // Special format for SHOW
}

void Interpreter::interpretSet(const std::shared_ptr<ASTNode>& node) {
    // SET command logic: Assign a variable a value
    std::string variableName = node->getChild(0)->evaluate();  // First child is the variable name
    std::string value = node->getChild(1)->evaluate();         // Second child is the value
    variables[variableName] = value;                           // Store in the interpreter's variable map
}

void Interpreter::interpretAssign(const std::shared_ptr<ASTNode>& node) {
    // ASSIGN command logic: Assign a variable a value, similar to SET
    std::string variableName = node->getChild(0)->evaluate();  // Variable name
    std::string value = node->getChild(1)->evaluate();         // Value to assign
    variables[variableName] = value;                           // Store in variables
}

void Interpreter::interpretSum(const std::shared_ptr<ASTNode>& node) {
    // SUM command logic: Adds a list of numeric values
    double sum = 0.0;
    for (const auto& child : node->getChildren()) {
        sum += std::stod(child->evaluate());  // Convert to double and add to sum
    }
    std::cout << "Sum: " << sum << std::endl;
}

void Interpreter::interpretAdd(const std::shared_ptr<ASTNode>& node) {
    // ADD command logic: Adds two numbers and prints the result
    double value1 = std::stod(node->getChild(0)->evaluate());
    double value2 = std::stod(node->getChild(1)->evaluate());
    double result = value1 + value2;
    std::cout << "Addition Result: " << result << std::endl;
}

void Interpreter::interpretSubtract(const std::shared_ptr<ASTNode>& node) {
    // SUBTRACT command logic: Subtracts the second value from the first and prints the result
    double value1 = std::stod(node->getChild(0)->evaluate());
    double value2 = std::stod(node->getChild(1)->evaluate());
    double result = value1 - value2;
    std::cout << "Subtraction Result: " << result << std::endl;
}

void Interpreter::interpretMultiply(const std::shared_ptr<ASTNode>& node) {
    // MULTIPLY command logic: Multiplies two values and prints the result
    double value1 = std::stod(node->getChild(0)->evaluate());
    double value2 = std::stod(node->getChild(1)->evaluate());
    double result = value1 * value2;
    std::cout << "Multiplication Result: " << result << std::endl;
}

void Interpreter::interpretDivide(const std::shared_ptr<ASTNode>& node) {
    // DIVIDE command logic: Divides the first value by the second and prints the result
    double value1 = std::stod(node->getChild(0)->evaluate());
    double value2 = std::stod(node->getChild(1)->evaluate());
    if (value2 != 0) {
        double result = value1 / value2;
        std::cout << "Division Result: " << result << std::endl;
    } else {
        std::cout << "Error: Division by zero" << std::endl;
    }
}

void Interpreter::interpretMod(const std::shared_ptr<ASTNode>& node) {
    // MOD command logic: Finds the remainder of division (modulus) of two numbers
    int value1 = std::stoi(node->getChild(0)->evaluate());
    int value2 = std::stoi(node->getChild(1)->evaluate());
    if (value2 != 0) {
        int result = value1 % value2;
        std::cout << "Modulus Result: " << result << std::endl;
    } else {
        std::cout << "Error: Division by zero" << std::endl;
    }
}

void Interpreter::interpretIncrement(const std::shared_ptr<ASTNode>& node) {
    // INCREMENT command logic: Increments a variable's value by 1
    std::string variableName = node->getChild(0)->evaluate();
    if (variables.find(variableName) != variables.end()) {
        int currentValue = std::stoi(variables[variableName]);
        variables[variableName] = std::to_string(currentValue + 1);
        std::cout << variableName << " incremented to " << variables[variableName] << std::endl;
    } else {
        std::cout << "Error: Variable not found" << std::endl;
    }
}

void Interpreter::interpretDecrement(const std::shared_ptr<ASTNode>& node) {
    // DECREMENT command logic: Decrements a variable's value by 1
    std::string variableName = node->getChild(0)->evaluate();
    if (variables.find(variableName) != variables.end()) {
        int currentValue = std::stoi(variables[variableName]);
        variables[variableName] = std::to_string(currentValue - 1);
        std::cout << variableName << " decremented to " << variables[variableName] << std::endl;
    } else {
        std::cout << "Error: Variable not found" << std::endl;
    }
}







// commands batch 2 (11-20)

void Interpreter::interpretAnd(const std::shared_ptr<ASTNode>& node) {
    // AND command logic: Logical AND between two conditions
    bool value1 = node->getChild(0)->evaluate() == "true";
    bool value2 = node->getChild(1)->evaluate() == "true";
    std::cout << "AND Result: " << (value1 && value2 ? "true" : "false") << std::endl;
}

void Interpreter::interpretOr(const std::shared_ptr<ASTNode>& node) {
    // OR command logic: Logical OR between two conditions
    bool value1 = node->getChild(0)->evaluate() == "true";
    bool value2 = node->getChild(1)->evaluate() == "true";
    std::cout << "OR Result: " << (value1 || value2 ? "true" : "false") << std::endl;
}

void Interpreter::interpretNot(const std::shared_ptr<ASTNode>& node) {
    // NOT command logic: Logical NOT on a condition
    bool value = node->getChild(0)->evaluate() == "true";
    std::cout << "NOT Result: " << (!value ? "true" : "false") << std::endl;
}

void Interpreter::interpretEqual(const std::shared_ptr<ASTNode>& node) {
    // EQUAL command logic: Checks if two values are equal
    std::string value1 = node->getChild(0)->evaluate();
    std::string value2 = node->getChild(1)->evaluate();
    std::cout << "EQUAL Result: " << (value1 == value2 ? "true" : "false") << std::endl;
}

void Interpreter::interpretGreater(const std::shared_ptr<ASTNode>& node) {
    // GREATER command logic: Checks if the first value is greater than the second
    double value1 = std::stod(node->getChild(0)->evaluate());
    double value2 = std::stod(node->getChild(1)->evaluate());
    std::cout << "GREATER Result: " << (value1 > value2 ? "true" : "false") << std::endl;
}

void Interpreter::interpretLess(const std::shared_ptr<ASTNode>& node) {
    // LESS command logic: Checks if the first value is less than the second
    double value1 = std::stod(node->getChild(0)->evaluate());
    double value2 = std::stod(node->getChild(1)->evaluate());
    std::cout << "LESS Result: " << (value1 < value2 ? "true" : "false") << std::endl;
}

void Interpreter::interpretGreaterOrEqual(const std::shared_ptr<ASTNode>& node) {
    // GREATER_OR_EQUAL command logic: Checks if the first value is greater than or equal to the second
    double value1 = std::stod(node->getChild(0)->evaluate());
    double value2 = std::stod(node->getChild(1)->evaluate());
    std::cout << "GREATER OR EQUAL Result: " << (value1 >= value2 ? "true" : "false") << std::endl;
}

void Interpreter::interpretLessOrEqual(const std::shared_ptr<ASTNode>& node) {
    // LESS_OR_EQUAL command logic: Checks if the first value is less than or equal to the second
    double value1 = std::stod(node->getChild(0)->evaluate());
    double value2 = std::stod(node->getChild(1)->evaluate());
    std::cout << "LESS OR EQUAL Result: " << (value1 <= value2 ? "true" : "false") << std::endl;
}

void Interpreter::interpretIf(const std::shared_ptr<ASTNode>& node) {
    // IF command logic: Conditional logic based on the first child (condition)
    bool condition = node->getChild(0)->evaluate() == "true";
    if (condition) {
        std::cout << "Condition is true, executing block..." << std::endl;
        // Execute the block (assuming it's the second child)
        interpret(node->getChild(1));
    } else {
        std::cout << "Condition is false, skipping block..." << std::endl;
    }
}

void Interpreter::interpretElse(const std::shared_ptr<ASTNode>& node) {
    // ELSE command logic: Executes if the previous IF condition was false
    std::cout << "ELSE block executing..." << std::endl;
    interpret(node->getChild(0));  // Execute the else block
}

// commands batch 3 (21-30)

void Interpreter::interpretElif(const std::shared_ptr<ASTNode>& node) {
    // ELIF command logic: Executes a block of code if the previous condition was false and this condition is true
    bool condition = node->getChild(0)->evaluate() == "true";
    if (condition) {
        std::cout << "ELIF condition is true, executing block..." << std::endl;
        interpret(node->getChild(1));
    } else {
        std::cout << "ELIF condition is false, skipping block..." << std::endl;
    }
}

void Interpreter::interpretEndif(const std::shared_ptr<ASTNode>& node) {
    // ENDIF command logic: Marks the end of an IF-ELSE block
    std::cout << "ENDIF reached, end of conditional block." << std::endl;
}

void Interpreter::interpretSwitch(const std::shared_ptr<ASTNode>& node) {
    // SWITCH command logic: Switches between cases based on a variable's value
    std::string switchValue = node->getChild(0)->evaluate();
    bool caseExecuted = false;
    for (size_t i = 1; i < node->children.size(); ++i) {
        if (node->getChild(i)->getNodeType() == "CASE" && node->getChild(i)->getChild(0)->evaluate() == switchValue) {
            std::cout << "Switch case matched: Executing case " << switchValue << std::endl;
            interpret(node->getChild(i)->getChild(1)); // Execute the case block
            caseExecuted = true;
            break;
        }
    }
    if (!caseExecuted) {
        std::cout << "No matching case found." << std::endl;
    }
}

void Interpreter::interpretCase(const std::shared_ptr<ASTNode>& node) {
    // CASE command logic: Represents a case in a SWITCH block
    // Handled by SWITCH itself, so no need for logic here
}

void Interpreter::interpretDefault(const std::shared_ptr<ASTNode>& node) {
    // DEFAULT command logic: Executes if no case matches in a SWITCH block
    std::cout << "DEFAULT case executing..." << std::endl;
    interpret(node->getChild(0));
}

void Interpreter::interpretEndcase(const std::shared_ptr<ASTNode>& node) {
    // ENDCASE command logic: Marks the end of a CASE block
    std::cout << "ENDCASE reached." << std::endl;
}

void Interpreter::interpretWhile(const std::shared_ptr<ASTNode>& node) {
    // WHILE command logic: Loops while the condition is true
    while (node->getChild(0)->evaluate() == "true") {
        std::cout << "WHILE condition is true, executing block..." << std::endl;
        interpret(node->getChild(1)); // Execute the loop block
    }
}

void Interpreter::interpretFor(const std::shared_ptr<ASTNode>& node) {
    // FOR command logic: Loops a specific number of times
    int start = std::stoi(node->getChild(0)->evaluate());
    int end = std::stoi(node->getChild(1)->evaluate());
    for (int i = start; i < end; ++i) {
        std::cout << "FOR loop iteration " << i << std::endl;
        interpret(node->getChild(2)); // Execute the loop block
    }
}

void Interpreter::interpretLoop(const std::shared_ptr<ASTNode>& node) {
    // LOOP command logic: General loop based on a condition
    while (node->getChild(0)->evaluate() == "true") {
        std::cout << "LOOP executing..." << std::endl;
        interpret(node->getChild(1)); // Execute the loop block
    }
}

void Interpreter::interpretDo(const std::shared_ptr<ASTNode>& node) {
    // DO command logic: Executes a block of code at least once, then checks the condition
    do {
        std::cout << "DO block executing..." << std::endl;
        interpret(node->getChild(0)); // Execute the block
    } while (node->getChild(1)->evaluate() == "true");
}

// commands batch 4 (31-40)


void Interpreter::interpretBreak(const std::shared_ptr<ASTNode>& node) {
    // BREAK command logic: Exits the nearest loop
    std::cout << "BREAK encountered, exiting loop." << std::endl;
    throw BreakException();  // Custom exception to break out of loop
}

void Interpreter::interpretContinue(const std::shared_ptr<ASTNode>& node) {
    // CONTINUE command logic: Skips the remaining part of the current loop iteration
    std::cout << "CONTINUE encountered, skipping iteration." << std::endl;
    throw ContinueException();  // Custom exception to continue to the next iteration
}

void Interpreter::interpretFunction(const std::shared_ptr<ASTNode>& node) {
    // FUNCTION command logic: Defines a new function
    std::string functionName = node->getChild(0)->evaluate();
    std::cout << "FUNCTION " << functionName << " defined." << std::endl;
    // Store function definition for later execution
    functionDefinitions[functionName] = node;
}

void Interpreter::interpretEndFunction(const std::shared_ptr<ASTNode>& node) {
    // ENDFUNCTION command logic: Marks the end of a function definition
    std::cout << "ENDFUNCTION reached." << std::endl;
}

void Interpreter::interpretReturn(const std::shared_ptr<ASTNode>& node) {
    // RETURN command logic: Returns a value from a function
    std::string returnValue = node->getChild(0)->evaluate();
    std::cout << "RETURN value: " << returnValue << std::endl;
    // Handle function return value
}

void Interpreter::interpretCall(const std::shared_ptr<ASTNode>& node) {
    // CALL command logic: Calls a function
    std::string functionName = node->getChild(0)->evaluate();
    std::cout << "CALL function: " << functionName << std::endl;
    if (functionDefinitions.find(functionName) != functionDefinitions.end()) {
        interpret(functionDefinitions[functionName]);
    } else {
        std::cerr << "Function " << functionName << " not defined." << std::endl;
    }
}

void Interpreter::interpretDef(const std::shared_ptr<ASTNode>& node) {
    // DEF command logic: Defines a new variable
    std::string variableName = node->getChild(0)->evaluate();
    std::string initialValue = node->getChild(1)->evaluate();
    variables[variableName] = initialValue;
    std::cout << "Variable " << variableName << " defined with value " << initialValue << std::endl;
}

void Interpreter::interpretList(const std::shared_ptr<ASTNode>& node) {
    // LIST command logic: Creates a new list
    std::string listName = node->getChild(0)->evaluate();
    lists[listName] = std::vector<std::string>();
    std::cout << "LIST " << listName << " created." << std::endl;
}

void Interpreter::interpretAppend(const std::shared_ptr<ASTNode>& node) {
    // APPEND command logic: Adds an item to a list
    std::string listName = node->getChild(0)->evaluate();
    std::string item = node->getChild(1)->evaluate();
    if (lists.find(listName) != lists.end()) {
        lists[listName].push_back(item);
        std::cout << "APPEND item " << item << " to list " << listName << std::endl;
    } else {
        std::cerr << "List " << listName << " not defined." << std::endl;
    }
}

void Interpreter::interpretInsert(const std::shared_ptr<ASTNode>& node) {
    // INSERT command logic: Inserts an item at a specific index in a list
    std::string listName = node->getChild(0)->evaluate();
    int index = std::stoi(node->getChild(1)->evaluate());
    std::string item = node->getChild(2)->evaluate();
    if (lists.find(listName) != lists.end()) {
        if (index >= 0 && index <= lists[listName].size()) {
            lists[listName].insert(lists[listName].begin() + index, item);
            std::cout << "INSERT item " << item << " at index " << index << " in list " << listName << std::endl;
        } else {
            std::cerr << "Index " << index << " out of bounds for list " << listName << std::endl;
        }
    } else {
        std::cerr << "List " << listName << " not defined." << std::endl;
    }
}

// batch 4

// Commands 41 to 50 implementation in Interpreter.cpp

void Interpreter::interpretRemove(const std::shared_ptr<ASTNode>& node) {
    // REMOVE command logic: Removes an item from a list
    std::string listName = node->getChild(0)->evaluate();
    std::string item = node->getChild(1)->evaluate();
    if (lists.find(listName) != lists.end()) {
        auto& list = lists[listName];
        auto it = std::find(list.begin(), list.end(), item);
        if (it != list.end()) {
            list.erase(it);
            std::cout << "REMOVE item " << item << " from list " << listName << std::endl;
        } else {
            std::cerr << "Item " << item << " not found in list " << listName << std::endl;
        }
    } else {
        std::cerr << "List " << listName << " not defined." << std::endl;
    }
}

void Interpreter::interpretPop(const std::shared_ptr<ASTNode>& node) {
    // POP command logic: Removes the last item from a list
    std::string listName = node->getChild(0)->evaluate();
    if (lists.find(listName) != lists.end()) {
        if (!lists[listName].empty()) {
            lists[listName].pop_back();
            std::cout << "POP last item from list " << listName << std::endl;
        } else {
            std::cerr << "List " << listName << " is empty." << std::endl;
        }
    } else {
        std::cerr << "List " << listName << " not defined." << std::endl;
    }
}

void Interpreter::interpretSlice(const std::shared_ptr<ASTNode>& node) {
    // SLICE command logic: Extracts a portion of a list
    std::string listName = node->getChild(0)->evaluate();
    int startIndex = std::stoi(node->getChild(1)->evaluate());
    int endIndex = std::stoi(node->getChild(2)->evaluate());
    if (lists.find(listName) != lists.end()) {
        auto& list = lists[listName];
        if (startIndex >= 0 && endIndex <= list.size() && startIndex < endIndex) {
            std::vector<std::string> sliced(list.begin() + startIndex, list.begin() + endIndex);
            std::cout << "SLICE from " << startIndex << " to " << endIndex << " in list " << listName << ": ";
            for (const auto& item : sliced) {
                std::cout << item << " ";
            }
            std::cout << std::endl;
        } else {
            std::cerr << "Invalid slice range for list " << listName << std::endl;
        }
    } else {
        std::cerr << "List " << listName << " not defined." << std::endl;
    }
}

void Interpreter::interpretLength(const std::shared_ptr<ASTNode>& node) {
    // LENGTH command logic: Returns the number of items in a list
    std::string listName = node->getChild(0)->evaluate();
    if (lists.find(listName) != lists.end()) {
        std::cout << "LENGTH of list " << listName << ": " << lists[listName].size() << std::endl;
    } else {
        std::cerr << "List " << listName << " not defined." << std::endl;
    }
}

void Interpreter::interpretIndex(const std::shared_ptr<ASTNode>& node) {
    // INDEX command logic: Returns the index of an item in a list
    std::string listName = node->getChild(0)->evaluate();
    std::string item = node->getChild(1)->evaluate();
    if (lists.find(listName) != lists.end()) {
        auto& list = lists[listName];
        auto it = std::find(list.begin(), list.end(), item);
        if (it != list.end()) {
            std::cout << "INDEX of item " << item << " in list " << listName << ": " << std::distance(list.begin(), it) << std::endl;
        } else {
            std::cerr << "Item " << item << " not found in list " << listName << std::endl;
        }
    } else {
        std::cerr << "List " << listName << " not defined." << std::endl;
    }
}

void Interpreter::interpretSort(const std::shared_ptr<ASTNode>& node) {
    // SORT command logic: Sorts a list in ascending order
    std::string listName = node->getChild(0)->evaluate();
    if (lists.find(listName) != lists.end()) {
        std::sort(lists[listName].begin(), lists[listName].end());
        std::cout << "SORTED list " << listName << " in ascending order." << std::endl;
    } else {
        std::cerr << "List " << listName << " not defined." << std::endl;
    }
}

void Interpreter::interpretReverse(const std::shared_ptr<ASTNode>& node) {
    // REVERSE command logic: Reverses the order of items in a list
    std::string listName = node->getChild(0)->evaluate();
    if (lists.find(listName) != lists.end()) {
        std::reverse(lists[listName].begin(), lists[listName].end());
        std::cout << "REVERSED list " << listName << std::endl;
    } else {
        std::cerr << "List " << listName << " not defined." << std::endl;
    }
}

void Interpreter::interpretDict(const std::shared_ptr<ASTNode>& node) {
    // DICT command logic: Creates a new dictionary
    std::string dictName = node->getChild(0)->evaluate();
    dictionaries[dictName] = std::unordered_map<std::string, std::string>();
    std::cout << "DICT " << dictName << " created." << std::endl;
}

void Interpreter::interpretSetKey(const std::shared_ptr<ASTNode>& node) {
    // SET_KEY command logic: Sets a key-value pair in a dictionary
    std::string dictName = node->getChild(0)->evaluate();
    std::string key = node->getChild(1)->evaluate();
    std::string value = node->getChild(2)->evaluate();
    if (dictionaries.find(dictName) != dictionaries.end()) {
        dictionaries[dictName][key] = value;
        std::cout << "SET key " << key << " to value " << value << " in dictionary " << dictName << std::endl;
    } else {
        std::cerr << "Dictionary " << dictName << " not defined." << std::endl;
    }
}

void Interpreter::interpretGetKey(const std::shared_ptr<ASTNode>& node) {
    // GET_KEY command logic: Retrieves the value for a key in a dictionary
    std::string dictName = node->getChild(0)->evaluate();
    std::string key = node->getChild(1)->evaluate();
    if (dictionaries.find(dictName) != dictionaries.end()) {
        if (dictionaries[dictName].find(key) != dictionaries[dictName].end()) {
            std::cout << "GET key " << key << " from dictionary " << dictName << ": " << dictionaries[dictName][key] << std::endl;
        } else {
            std::cerr << "Key " << key << " not found in dictionary " << dictName << std::endl;
        }
    } else {
        std::cerr << "Dictionary " << dictName << " not defined." << std::endl;
    }
}

// batch 5
void Interpreter::interpretRemoveKey(const std::shared_ptr<ASTNode>& node) {
    // REMOVE_KEY command logic: Removes a key-value pair from a dictionary
    std::string dictName = node->getChild(0)->evaluate();
    std::string key = node->getChild(1)->evaluate();
    if (dictionaries.find(dictName) != dictionaries.end()) {
        auto& dict = dictionaries[dictName];
        if (dict.find(key) != dict.end()) {
            dict.erase(key);
            std::cout << "REMOVE key " << key << " from dictionary " << dictName << std::endl;
        } else {
            std::cerr << "Key " << key << " not found in dictionary " << dictName << std::endl;
        }
    } else {
        std::cerr << "Dictionary " << dictName << " not defined." << std::endl;
    }
}
void Interpreter::interpretHasKey(const std::shared_ptr<ASTNode>& node) {
    // HAS_KEY command logic: Checks if a dictionary contains a key
    std::string dictName = node->getChild(0)->evaluate();
    std::string key = node->getChild(1)->evaluate();
    if (dictionaries.find(dictName) != dictionaries.end()) {
        auto& dict = dictionaries[dictName];
        if (dict.find(key) != dict.end()) {
            std::cout << "HAS_KEY: Dictionary " << dictName << " contains key " << key << std::endl;
        } else {
            std::cout << "HAS_KEY: Dictionary " << dictName << " does not contain key " << key << std::endl;
        }
    } else {
        std::cerr << "Dictionary " << dictName << " not defined." << std::endl;
    }
}
void Interpreter::interpretKeys(const std::shared_ptr<ASTNode>& node) {
    // KEYS command logic: Returns all the keys in a dictionary
    std::string dictName = node->getChild(0)->evaluate();
    if (dictionaries.find(dictName) != dictionaries.end()) {
        auto& dict = dictionaries[dictName];
        std::cout << "KEYS in dictionary " << dictName << ": ";
        for (const auto& pair : dict) {
            std::cout << pair.first << " ";
        }
        std::cout << std::endl;
    } else {
        std::cerr << "Dictionary " << dictName << " not defined." << std::endl;
    }
}
void Interpreter::interpretValues(const std::shared_ptr<ASTNode>& node) {
    // VALUES command logic: Returns all the values in a dictionary
    std::string dictName = node->getChild(0)->evaluate();
    if (dictionaries.find(dictName) != dictionaries.end()) {
        auto& dict = dictionaries[dictName];
        std::cout << "VALUES in dictionary " << dictName << ": ";
        for (const auto& pair : dict) {
            std::cout << pair.second << " ";
        }
        std::cout << std::endl;
    } else {
        std::cerr << "Dictionary " << dictName << " not defined." << std::endl;
    }
}
void Interpreter::interpretItems(const std::shared_ptr<ASTNode>& node) {
    // ITEMS command logic: Returns all key-value pairs in a dictionary
    std::string dictName = node->getChild(0)->evaluate();
    if (dictionaries.find(dictName) != dictionaries.end()) {
        auto& dict = dictionaries[dictName];
        std::cout << "ITEMS in dictionary " << dictName << ": ";
        for (const auto& pair : dict) {
            std::cout << pair.first << ": " << pair.second << ", ";
        }
        std::cout << std::endl;
    } else {
        std::cerr << "Dictionary " << dictName << " not defined." << std::endl;
    }
}
void Interpreter::interpretOpen(const std::shared_ptr<ASTNode>& node) {
    // OPEN command logic: Opens a file for reading or writing
    std::string filename = node->getChild(0)->evaluate();
    std::string mode = node->getChild(1)->evaluate();
    if (mode == "r") {
        files[filename].open(filename, std::ifstream::in);
        std::cout << "File " << filename << " opened for reading." << std::endl;
    } else if (mode == "w") {
        files[filename].open(filename, std::ofstream::out);
        std::cout << "File " << filename << " opened for writing." << std::endl;
    } else {
        std::cerr << "Invalid mode for opening file " << filename << std::endl;
    }
}
void Interpreter::interpretRead(const std::shared_ptr<ASTNode>& node) {
    // READ command logic: Reads the entire contents of a file
    std::string filename = node->getChild(0)->evaluate();
    if (files.find(filename) != files.end() && files[filename].is_open()) {
        std::string content((std::istreambuf_iterator<char>(files[filename])), std::istreambuf_iterator<char>());
        std::cout << "READ from file " << filename << ": " << content << std::endl;
    } else {
        std::cerr << "File " << filename << " not opened or does not exist." << std::endl;
    }
}
void Interpreter::interpretWrite(const std::shared_ptr<ASTNode>& node) {
    // WRITE command logic: Writes a string to a file
    std::string filename = node->getChild(0)->evaluate();
    std::string content = node->getChild(1)->evaluate();
    if (files.find(filename) != files.end() && files[filename].is_open()) {
        files[filename] << content;
        std::cout << "WROTE to file " << filename << ": " << content << std::endl;
    } else {
        std::cerr << "File " << filename << " not opened or does not exist." << std::endl;
    }
}
void Interpreter::interpretClose(const std::shared_ptr<ASTNode>& node) {
    // CLOSE command logic: Closes an opened file
    std::string filename = node->getChild(0)->evaluate();
    if (files.find(filename) != files.end() && files[filename].is_open()) {
        files[filename].close();
        std::cout << "File " << filename << " closed." << std::endl;
    } else {
        std::cerr << "File " << filename << " not opened or does not exist." << std::endl;
    }
}
void Interpreter::interpretDelete(const std::shared_ptr<ASTNode>& node) {
    // DELETE command logic: Deletes a file
    std::string filename = node->getChild(0)->evaluate();
    if (std::remove(filename.c_str()) == 0) {
        std::cout << "File " << filename << " deleted." << std::endl;
    } else {
        std::cerr << "Failed to delete file " << filename << std::endl;
    }
}
// batch 6
// RENAME
void Interpreter::interpretRename(const std::shared_ptr<ASTNode>& node) {
    std::string oldName = node->getChild(0)->evaluate();
    std::string newName = node->getChild(1)->evaluate();
    if (lists.find(oldName) != lists.end()) {
        lists[newName] = lists[oldName];
        lists.erase(oldName);
        std::cout << "RENAME list " << oldName << " to " << newName << std::endl;
    } else {
        std::cerr << "List " << oldName << " not found." << std::endl;
    }
}

// EXISTS
void Interpreter::interpretExists(const std::shared_ptr<ASTNode>& node) {
    std::string listName = node->getChild(0)->evaluate();
    if (lists.find(listName) != lists.end()) {
        std::cout << "EXISTS: List " << listName << " is defined." << std::endl;
    } else {
        std::cout << "EXISTS: List " << listName << " is not defined." << std::endl;
    }
}

// INPUT
void Interpreter::interpretInput(const std::shared_ptr<ASTNode>& node) {
    std::string prompt = node->getChild(0)->evaluate();
    std::string input;
    std::cout << prompt;
    std::getline(std::cin, input);
    std::cout << "INPUT received: " << input << std::endl;
}

// OUTPUT
void Interpreter::interpretOutput(const std::shared_ptr<ASTNode>& node) {
    std::string message = node->getChild(0)->evaluate();
    std::cout << "OUTPUT: " << message << std::endl;
}

// READLINE
void Interpreter::interpretReadLine(const std::shared_ptr<ASTNode>& node) {
    std::string filename = node->getChild(0)->evaluate();
    std::ifstream file(filename);
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::cout << line << std::endl;
        }
        file.close();
    } else {
        std::cerr << "Failed to open file " << filename << std::endl;
    }
}

// WRITELINE
void Interpreter::interpretWriteLine(const std::shared_ptr<ASTNode>& node) {
    std::string message = node->getChild(0)->evaluate();
    std::cout << message << std::endl;
}

// CLEAR
void Interpreter::interpretClear(const std::shared_ptr<ASTNode>& node) {
    std::string listName = node->getChild(0)->evaluate();
    if (lists.find(listName) != lists.end()) {
        lists[listName].clear();
        std::cout << "CLEAR list " << listName << std::endl;
    } else {
        std::cerr << "List " << listName << " not defined." << std::endl;
    }
}
// TRY
    void interpretTry(const std::shared_ptr<ASTNode>& node) {
        std::string blockCode = node->getChild(0)->evaluate();
        try {
            // Execute the TRY block code
            std::cout << "Executing TRY block code: " << blockCode << std::endl;
            // Placeholder for actual execution logic
        } catch (const std::exception& e) {
            // Handle any exceptions that occur during TRY block execution
            std::cerr << "Exception caught in TRY block: " << e.what() << std::endl;
        }
    }

    // EXCEPT
    void interpretExcept(const std::shared_ptr<ASTNode>& node) {
        std::string blockCode = node->getChild(0)->evaluate();
        try {
            // Execute the EXCEPT block code if an exception is thrown
            std::cout << "Executing EXCEPT block code: " << blockCode << std::endl;
            // Placeholder for actual exception handling logic
        } catch (const std::exception& e) {
            // Handle any exceptions that occur during EXCEPT block execution
            std::cerr << "Exception caught in EXCEPT block: " << e.what() << std::endl;
        }
    }

    // FINALLY
    void interpretFinally(const std::shared_ptr<ASTNode>& node) {
        std::string blockCode = node->getChild(0)->evaluate();
        try {
            // Execute the FINALLY block code
            std::cout << "Executing FINALLY block code: " << blockCode << std::endl;
            // Placeholder for actual finalization logic
        } catch (const std::exception& e) {
            // Handle any exceptions that occur during FINALLY block execution
            std::cerr << "Exception caught in FINALLY block: " << e.what() << std::endl;
        }
    }

    // RAISE
    void interpretRaise(const std::shared_ptr<ASTNode>& node) {
        std::string exceptionMessage = node->getChild(0)->evaluate();
        // Simulate raising an exception with the given message
        std::cerr << "RAISE exception: " << exceptionMessage << std::endl;
        throw std::runtime_error(exceptionMessage); // Simulate throwing an exception
    }


// batch 6 
// WRITELINE
void Interpreter::interpretWriteLine(const std::shared_ptr<ASTNode>& node) {
    std::string message = node->getChild(0)->evaluate();
    std::cout << message << std::endl;
}

// CLEAR
void Interpreter::interpretClear(const std::shared_ptr<ASTNode>& node) {
    // Implement CLEAR screen logic here
    std::cout << "CLEAR screen" << std::endl;
}

// TRY
void Interpreter::interpretTry(const std::shared_ptr<ASTNode>& node) {
    std::string blockCode = node->getChild(0)->evaluate();
    // Implement TRY block handling here
    std::cout << "TRY block code: " << blockCode << std::endl;
}

// EXCEPT
void Interpreter::interpretExcept(const std::shared_ptr<ASTNode>& node) {
    std::string blockCode = node->getChild(0)->evaluate();
    // Implement EXCEPT block handling here
    std::cout << "EXCEPT block code: " << blockCode << std::endl;
}

// FINALLY
void Interpreter::interpretFinally(const std::shared_ptr<ASTNode>& node) {
    std::string blockCode = node->getChild(0)->evaluate();
    // Implement FINALLY block handling here
    std::cout << "FINALLY block code: " << blockCode << std::endl;
}

// RAISE
void Interpreter::interpretRaise(const std::shared_ptr<ASTNode>& node) {
    std::string exceptionMessage = node->getChild(0)->evaluate();
    // Implement RAISE exception handling here
    std::cerr << "RAISE exception: " << exceptionMessage << std::endl;
}

// ASSERT
void Interpreter::interpretAssert(const std::shared_ptr<ASTNode>& node) {
    bool condition = node->getChild(0)->evaluate() == "true"; // Assume evaluate() returns a string
    std::string message = node->getChild(1)->evaluate();
    if (!condition) {
        std::cerr << "ASSERT failed: " << message << std::endl;
    }
}

// SQRT
void Interpreter::interpretSqrt(const std::shared_ptr<ASTNode>& node) {
    double number = std::stod(node->getChild(0)->evaluate());
    std::cout << "SQRT of " << number << ": " << std::sqrt(number) << std::endl;
}

// POW
void Interpreter::interpretPow(const std::shared_ptr<ASTNode>& node) {
    double base = std::stod(node->getChild(0)->evaluate());
    double exponent = std::stod(node->getChild(1)->evaluate());
    std::cout << "POW of " << base << " to " << exponent << ": " << std::pow(base, exponent) << std::endl;
}

// ABS
void Interpreter::interpretAbs(const std::shared_ptr<ASTNode>& node) {
    double number = std::stod(node->getChild(0)->evaluate());
    std::cout << "ABS of " << number << ": " << std::abs(number) << std::endl;
}

// MIN
void Interpreter::interpretMin(const std::shared_ptr<ASTNode>& node) {
    double num1 = std::stod(node->getChild(0)->evaluate());
    double num2 = std::stod(node->getChild(1)->evaluate());
    std::cout << "MIN of " << num1 << " and " << num2 << ": " << std::min(num1, num2) << std::endl;
}

// MAX
void Interpreter::interpretMax(const std::shared_ptr<ASTNode>& node) {
    double num1 = std::stod(node->getChild(0)->evaluate());
    double num2 = std::stod(node->getChild(1)->evaluate());
    std::cout << "MAX of " << num1 << " and " << num2 << ": " << std::max(num1, num2) << std::endl;
}



//batch 7

// ROUND
void Interpreter::interpretRound(const std::shared_ptr<ASTNode>& node) {
    double number = std::stod(node->getChild(0)->evaluate());
    std::cout << "ROUND of " << number << ": " << std::round(number) << std::endl;
}

// CEIL
void Interpreter::interpretCeil(const std::shared_ptr<ASTNode>& node) {
    double number = std::stod(node->getChild(0)->evaluate());
    std::cout << "CEIL of " << number << ": " << std::ceil(number) << std::endl;
}

// FLOOR
void Interpreter::interpretFloor(const std::shared_ptr<ASTNode>& node) {
    double number = std::stod(node->getChild(0)->evaluate());
    std::cout << "FLOOR of " << number << ": " << std::floor(number) << std::endl;
}

// RANDOM
void Interpreter::interpretRandom(const std::shared_ptr<ASTNode>& node) {
    int min = std::stoi(node->getChild(0)->evaluate());
    int max = std::stoi(node->getChild(1)->evaluate());
    std::cout << "RANDOM number between " << min << " and " << max << ": " << (rand() % (max - min + 1) + min) << std::endl;
}

// CONCAT
void Interpreter::interpretConcat(const std::shared_ptr<ASTNode>& node) {
    std::string str1 = node->getChild(0)->evaluate();
    std::string str2 = node->getChild(1)->evaluate();
    std::cout << "CONCAT of \"" << str1 << "\" and \"" << str2 << "\": " << str1 + str2 << std::endl;
}

// SPLIT
void Interpreter::interpretSplit(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::string delimiter = node->getChild(1)->evaluate();
    size_t pos = 0;
    std::vector<std::string> tokens;
    while ((pos = str.find(delimiter)) != std::string::npos) {
        tokens.push_back(str.substr(0, pos));
        str.erase(0, pos + delimiter.length());
    }
    tokens.push_back(str); // Add the last token
    std::cout << "SPLIT result: ";
    for (const auto& token : tokens) {
        std::cout << "\"" << token << "\" ";
    }
    std::cout << std::endl;
}

// REPLACE
void Interpreter::interpretReplace(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::string oldSubstr = node->getChild(1)->evaluate();
    std::string newSubstr = node->getChild(2)->evaluate();
    size_t pos = 0;
    while ((pos = str.find(oldSubstr, pos)) != std::string::npos) {
        str.replace(pos, oldSubstr.length(), newSubstr);
        pos += newSubstr.length();
    }
    std::cout << "REPLACE result: " << str << std::endl;
}

// SUBSTRING
void Interpreter::interpretSubstring(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    int start = std::stoi(node->getChild(1)->evaluate());
    int length = std::stoi(node->getChild(2)->evaluate());
    std::cout << "SUBSTRING from " << start << " with length " << length << ": " << str.substr(start, length) << std::endl;
}

// UPPER
void Interpreter::interpretUpper(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::transform(str.begin(), str.end(), str.begin(), ::toupper);
    std::cout << "UPPER case: " << str << std::endl;
}

// LOWER
void Interpreter::interpretLower(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::transform(str.begin(), str.end(), str.begin(), ::tolower);
    std::cout << "LOWER case: " << str << std::endl;
}

// STRIP
void Interpreter::interpretStrip(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::string result = std::regex_replace(str, std::regex("^\\s+|\\s+$"), ""); // Regex to strip leading and trailing spaces
    std::cout << "STRIP result: \"" << result << "\"" << std::endl;
}

// STARTSWITH
void Interpreter::interpretStartsWith(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::string prefix = node->getChild(1)->evaluate();
    std::cout << "STARTSWITH \"" << prefix << "\" in \"" << str << "\": " << (str.find(prefix) == 0 ? "true" : "false") << std::endl;
}





//batch 8 


// ROUND
void Interpreter::interpretRound(const std::shared_ptr<ASTNode>& node) {
    double number = std::stod(node->getChild(0)->evaluate());
    std::cout << "ROUND of " << number << ": " << std::round(number) << std::endl;
}

// CEIL
void Interpreter::interpretCeil(const std::shared_ptr<ASTNode>& node) {
    double number = std::stod(node->getChild(0)->evaluate());
    std::cout << "CEIL of " << number << ": " << std::ceil(number) << std::endl;
}

// FLOOR
void Interpreter::interpretFloor(const std::shared_ptr<ASTNode>& node) {
    double number = std::stod(node->getChild(0)->evaluate());
    std::cout << "FLOOR of " << number << ": " << std::floor(number) << std::endl;
}

// RANDOM
void Interpreter::interpretRandom(const std::shared_ptr<ASTNode>& node) {
    int min = std::stoi(node->getChild(0)->evaluate());
    int max = std::stoi(node->getChild(1)->evaluate());
    std::cout << "RANDOM number between " << min << " and " << max << ": " << (rand() % (max - min + 1) + min) << std::endl;
}

// CONCAT
void Interpreter::interpretConcat(const std::shared_ptr<ASTNode>& node) {
    std::string str1 = node->getChild(0)->evaluate();
    std::string str2 = node->getChild(1)->evaluate();
    std::cout << "CONCAT of \"" << str1 << "\" and \"" << str2 << "\": " << str1 + str2 << std::endl;
}

// SPLIT
void Interpreter::interpretSplit(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::string delimiter = node->getChild(1)->evaluate();
    size_t pos = 0;
    std::vector<std::string> tokens;
    while ((pos = str.find(delimiter)) != std::string::npos) {
        tokens.push_back(str.substr(0, pos));
        str.erase(0, pos + delimiter.length());
    }
    tokens.push_back(str); // Add the last token
    std::cout << "SPLIT result: ";
    for (const auto& token : tokens) {
        std::cout << "\"" << token << "\" ";
    }
    std::cout << std::endl;
}

// REPLACE
void Interpreter::interpretReplace(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::string oldSubstr = node->getChild(1)->evaluate();
    std::string newSubstr = node->getChild(2)->evaluate();
    size_t pos = 0;
    while ((pos = str.find(oldSubstr, pos)) != std::string::npos) {
        str.replace(pos, oldSubstr.length(), newSubstr);
        pos += newSubstr.length();
    }
    std::cout << "REPLACE result: " << str << std::endl;
}

// SUBSTRING
void Interpreter::interpretSubstring(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    int start = std::stoi(node->getChild(1)->evaluate());
    int length = std::stoi(node->getChild(2)->evaluate());
    std::cout << "SUBSTRING from " << start << " with length " << length << ": " << str.substr(start, length) << std::endl;
}

// UPPER
void Interpreter::interpretUpper(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::transform(str.begin(), str.end(), str.begin(), ::toupper);
    std::cout << "UPPER case: " << str << std::endl;
}

// LOWER
void Interpreter::interpretLower(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::transform(str.begin(), str.end(), str.begin(), ::tolower);
    std::cout << "LOWER case: " << str << std::endl;
}

// STRIP
void Interpreter::interpretStrip(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::string result = std::regex_replace(str, std::regex("^\\s+|\\s+$"), ""); // Regex to strip leading and trailing spaces
    std::cout << "STRIP result: \"" << result << "\"" << std::endl;
}

// STARTSWITH
void Interpreter::interpretStartsWith(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::string prefix = node->getChild(1)->evaluate();
    std::cout << "STARTSWITH \"" << prefix << "\" in \"" << str << "\": " << (str.find(prefix) == 0 ? "true" : "false") << std::endl;
}



//batch 9 

// STARTSWITH
void Interpreter::interpretStartsWith(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::string prefix = node->getChild(1)->evaluate();
    std::cout << "STARTSWITH \"" << prefix << "\" in \"" << str << "\": " << (str.find(prefix) == 0 ? "true" : "false") << std::endl;
}

// ENDSWITH
void Interpreter::interpretEndsWith(const std::shared_ptr<ASTNode>& node) {
    std::string str = node->getChild(0)->evaluate();
    std::string suffix = node->getChild(1)->evaluate();
    std::cout << "ENDSWITH \"" << suffix << "\" in \"" << str << "\": " << (str.rfind(suffix) == (str.length() - suffix.length()) ? "true" : "false") << std::endl;
}

// NOW
void Interpreter::interpretNow(const std::shared_ptr<ASTNode>& node) {
    auto now = std::chrono::system_clock::now();
    auto nowTime = std::chrono::system_clock::to_time_t(now);
    std::cout << "NOW: " << std::ctime(&nowTime);
}

// TODAY
void Interpreter::interpretToday(const std::shared_ptr<ASTNode>& node) {
    auto now = std::chrono::system_clock::now();
    auto nowTime = std::chrono::system_clock::to_time_t(now);
    std::tm* localTime = std::localtime(&nowTime);
    std::cout << "TODAY: " << (localTime->tm_year + 1900) << "-" << (localTime->tm_mon + 1) << "-" << localTime->tm_mday << std::endl;
}

// TIMESTAMP
void Interpreter::interpretTimestamp(const std::shared_ptr<ASTNode>& node) {
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::seconds>(now.time_since_epoch()).count();
    std::cout << "TIMESTAMP: " << timestamp << std::endl;
}

// FORMAT_DATE
void Interpreter::interpretFormatDate(const std::shared_ptr<ASTNode>& node) {
    std::string format = node->getChild(0)->evaluate();
    auto now = std::chrono::system_clock::now();
    auto nowTime = std::chrono::system_clock::to_time_t(now);
    std::tm* localTime = std::localtime(&nowTime);

    char buffer[100];
    std::strftime(buffer, sizeof(buffer), format.c_str(), localTime);
    std::cout << "FORMAT_DATE: " << buffer << std::endl;
}

// whatever
// PARSE_DATE
void Interpreter::interpretParseDate(const std::shared_ptr<ASTNode>& node) {
    std::string dateString = node->getChild(0)->evaluate();
    std::string formatString = node->getChild(1)->evaluate();
    struct tm tm = {};
    std::stringstream ss(dateString);
    ss >> std::get_time(&tm, formatString.c_str());
    if (ss.fail()) {
        std::cerr << "PARSE_DATE failed for date: " << dateString << " with format: " << formatString << std::endl;
    } else {
        std::cout << "PARSE_DATE successful: " << std::put_time(&tm, "%c") << std::endl;
    }
}

// SLEEP
void Interpreter::interpretSleep(const std::shared_ptr<ASTNode>& node) {
    int milliseconds = std::stoi(node->getChild(0)->evaluate());
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    std::cout << "SLEEP for " << milliseconds << " milliseconds" << std::endl;
}

// EXECUTE
void Interpreter::interpretExecute(const std::shared_ptr<ASTNode>& node) {
    std::string command = node->getChild(0)->evaluate();
    int result = std::system(command.c_str());
    std::cout << "EXECUTE command: " << command << " with result: " << result << std::endl;
}

// RUN
void Interpreter::interpretRun(const std::shared_ptr<ASTNode>& node) {
    std::string scriptPath = node->getChild(0)->evaluate();
    std::ifstream script(scriptPath);
    if (!script.is_open()) {
        std::cerr << "Failed to open script: " << scriptPath << std::endl;
        return;
    }
    std::string line;
    while (std::getline(script, line)) {
        std::cout << "Running line: " << line << std::endl;
        // Execute line of script here
    }
    script.close();
    std::cout << "RUN script: " << scriptPath << std::endl;
}

// SHELL
void Interpreter::interpretShell(const std::shared_ptr<ASTNode>& node) {
    std::string command = node->getChild(0)->evaluate();
    int result = std::system(command.c_str());
    std::cout << "SHELL command: " << command << " with result: " << result << std::endl;
}

// EXIT
void Interpreter::interpretExit(const std::shared_ptr<ASTNode>& node) {
    std::cout << "EXIT command invoked. Terminating the interpreter." << std::endl;
    std::exit(0);  // Exits the program
}

// CLEAR_SCREEN
void Interpreter::interpretClearScreen(const std::shared_ptr<ASTNode>& node) {
    std::cout << "\033[2J\033[1;1H";  // ANSI escape codes for clearing the screen
    std::cout << "Screen cleared." << std::endl;
}

// PAUSE
void Interpreter::interpretPause(const std::shared_ptr<ASTNode>& node) {
    std::cout << "PAUSE command invoked. Press Enter to continue...";
    std::cin.get();  // Waits for user input
}

// DEBUG
void Interpreter::interpretDebug(const std::shared_ptr<ASTNode>& node) {
    std::string debugMessage = node->getChild(0)->evaluate();
    std::cerr << "DEBUG: " << debugMessage << std::endl;
}

// LOG
void Interpreter::interpretLog(const std::shared_ptr<ASTNode>& node) {
    std::string logMessage = node->getChild(0)->evaluate();
    std::cout << "LOG: " << logMessage << std::endl;
}

// TRACE
void Interpreter::interpretTrace(const std::shared_ptr<ASTNode>& node) {
    std::string traceMessage = node->getChild(0)->evaluate();
    std::cerr << "TRACE: " << traceMessage << std::endl;
}

// INSPECT
void Interpreter::interpretInspect(const std::shared_ptr<ASTNode>& node) {
    std::string inspectData = node->getChild(0)->evaluate();
    std::cout << "INSPECT data: " << inspectData << std::endl;
}

// PROFILE
void Interpreter::interpretProfile(const std::shared_ptr<ASTNode>& node) {
    std::string profileData = node->getChild(0)->evaluate();
    std::cout << "PROFILE data: " << profileData << std::endl;
}

// CONNECT
void Interpreter::interpretConnect(const std::shared_ptr<ASTNode>& node) {
    std::string connectionDetails = node->getChild(0)->evaluate();
    std::string ip = connectionDetails.substr(0, connectionDetails.find(':'));
    int port = std::stoi(connectionDetails.substr(connectionDetails.find(':') + 1));

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        std::cerr << "Failed to create socket." << std::endl;
        return;
    }

    struct sockaddr_in servaddr = {};
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip.c_str(), &servaddr.sin_addr) <= 0) {
        std::cerr << "Invalid address/ Address not supported." << std::endl;
        close(sockfd);
        return;
    }

    if (connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        std::cerr << "Connection Failed." << std::endl;
        close(sockfd);
        return;
    }

    connections[sockfd] = servaddr;  // Save connection
    std::cout << "Connected to: " << connectionDetails << std::endl;
}

// DISCONNECT
void Interpreter::interpretDisconnect(const std::shared_ptr<ASTNode>& node) {
    int sockfd = std::stoi(node->getChild(0)->evaluate());
    if (connections.find(sockfd) != connections.end()) {
        close(sockfd);
        connections.erase(sockfd);
        std::cout << "Disconnected socket: " << sockfd << std::endl;
    } else {
        std::cerr << "Socket " << sockfd << " not found." << std::endl;
    }
}

// SEND
void Interpreter::interpretSend(const std::shared_ptr<ASTNode>& node) {
    int sockfd = std::stoi(node->getChild(0)->evaluate());
    std::string data = node->getChild(1)->evaluate();

    if (connections.find(sockfd) != connections.end()) {
        send(sockfd, data.c_str(), data.length(), 0);
        std::cout << "SEND data: " << data << " to socket: " << sockfd << std::endl;
    } else {
        std::cerr << "Socket " << sockfd << " not found." << std::endl;
    }
}

// RECEIVE
void Interpreter::interpretReceive(const std::shared_ptr<ASTNode>& node) {
    int sockfd = std::stoi(node->getChild(0)->evaluate());
    char buffer[1024] = {0};
    
    if (connections.find(sockfd) != connections.end()) {
        int len = recv(sockfd, buffer, sizeof(buffer), 0);
        if (len > 0) {
            std::cout << "RECEIVED data from socket " << sockfd << ": " << std::string(buffer, len) << std::endl;
        } else {
            std::cerr << "No data received or connection error for socket " << sockfd << std::endl;
        }
    } else {
        std::cerr << "Socket " << sockfd << " not found." << std::endl;
    }
}

// PING
void Interpreter::interpretPing(const std::shared_ptr<ASTNode>& node) {
    std::string address = node->getChild(0)->evaluate();
    std::string command = "ping -c 4 " + address;  // Ping 4 times (Unix-like systems)
    
    std::cout << "PING address: " << address << std::endl;
    
    // Execute the ping command and print the output
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        std::cerr << "Failed to run ping command." << std::endl;
        return;
    }

    char buffer[128];
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        std::cout << buffer;
    }

    int exitCode = pclose(pipe);
    if (exitCode != 0) {
        std::cerr << "Ping command failed with exit code " << exitCode << std::endl;
    }
}
// DRAW
void Interpreter::interpretDraw(const std::shared_ptr<ASTNode>& node) {
    std::string shape = node->getChild(0)->evaluate();
    std::cout << "DRAW shape: " << shape << std::endl;

    // Using SFML for drawing:
    sf::RenderWindow window(sf::VideoMode(800, 600), "Draw Example");
    sf::CircleShape circle(50); // Radius of 50
    circle.setFillColor(sf::Color::Green);

    window.clear();
    window.draw(circle);
    window.display();

    // Keep the window open
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
    }
}

// RENDER
void Interpreter::interpretRender(const std::shared_ptr<ASTNode>& node) {
    std::string element = node->getChild(0)->evaluate();
    std::cout << "RENDER element: " << element << std::endl;

    // Using SFML for rendering:
    sf::RenderWindow window(sf::VideoMode(800, 600), "Render Example");
    sf::Texture texture;
    if (texture.loadFromFile(element)) {
        sf::Sprite sprite(texture);
        window.clear();
        window.draw(sprite);
        window.display();
    } else {
        std::cerr << "Failed to load texture from file: " << element << std::endl;
    }

    // Keep the window open
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
    }
}

// UPDATE
void Interpreter::interpretUpdate(const std::shared_ptr<ASTNode>& node) {
    std::string updateInfo = node->getChild(0)->evaluate();
    std::cout << "UPDATE with information: " << updateInfo << std::endl;
    // Implement update logic here
}

// PLAY
void Interpreter::interpretPlay(const std::shared_ptr<ASTNode>& node) {
    std::string mediaFile = node->getChild(0)->evaluate();
    std::cout << "PLAY media file: " << mediaFile << std::endl;

    // Using SFML for audio playback:
    sf::Music music;
    if (!music.openFromFile(mediaFile)) {
        std::cerr << "Failed to load media file: " << mediaFile << std::endl;
        return;
    }
    music.play();

    // Keep the media playing
    while (music.getStatus() == sf::SoundSource::Playing) {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

// RECORD
void Interpreter::interpretRecord(const std::shared_ptr<ASTNode>& node) {
    std::string outputFile = node->getChild(0)->evaluate();
    std::cout << "RECORD audio to file: " << outputFile << std::endl;

    // Using SFML for audio recording
    sf::SoundBufferRecorder recorder;
    if (!recorder.start()) {
        std::cerr << "Failed to start recording." << std::endl;
        return;
    }
    isRecording = true;
    std::this_thread::sleep_for(std::chrono::seconds(10)); // Record for 10 seconds
    recorder.stop();
    isRecording = false;

    // Save the recorded data
    sf::SoundBuffer buffer = recorder.getBuffer();
    if (!buffer.saveToFile(outputFile)) {
        std::cerr << "Failed to save recorded data to file: " << outputFile << std::endl;
    }
}

// STOP_RECORDING
void Interpreter::interpretStopRecording(const std::shared_ptr<ASTNode>& node) {
    std::cout << "STOP_RECORDING command invoked." << std::endl;
    stopRecording();
}

// SAVE
void Interpreter::interpretSave(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "SAVE data to file: " << fileName << std::endl;

    // Implement file saving logic here
    std::ofstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    file << "Saved data"; // Replace with actual data
    file.close();
}

// LOAD
void Interpreter::interpretLoad(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "LOAD data from file: " << fileName << std::endl;

    // Implement file loading logic here
    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    std::string data;
    std::getline(file, data);
    std::cout << "Loaded data: " << data << std::endl;
}

// EXPORT
void Interpreter::interpretExport(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "EXPORT data to file: " << fileName << std::endl;

    // Implement data exporting logic here
    std::ofstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    file << "Exported data"; // Replace with actual data
    file.close();
}

// IMPORT
void Interpreter::interpretImport(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "IMPORT data from file: " << fileName << std::endl;

    // Implement data importing logic here
    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    std::string data;
    std::getline(file, data);
    std::cout << "Imported data: " << data << std::endl;
}

// COMPRESS
void Interpreter::interpretCompress(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "COMPRESS file: " << fileName << std::endl;

    // Using zlib for compression
    std::ifstream file(fileName, std::ios::binary);
    std::string compressedFileName = fileName + ".gz";
    std::ofstream compressedFile(compressedFileName, std::ios::binary);

    if (!file.is_open() || !compressedFile.is_open()) {
        std::cerr << "Failed to open file for compression: " << fileName << std::endl;
        return;
    }

    // Read file data
    std::string data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    uLong sourceLength = data.size();
    uLongf destLength = compressBound(sourceLength);
    std::vector<Bytef> compressedData(destLength);

    // Compress data
    int result = compress(compressedData.data(), &destLength, reinterpret_cast<const Bytef*>(data.data()), sourceLength);
    if (result != Z_OK) {
        std::cerr << "Compression failed: " << result << std::endl;
        return;
    }
    
    compressedFile.write(reinterpret_cast<const char*>(compressedData.data()), destLength);
    file.close();
    compressedFile.close();
}

// MOVE
void Interpreter::interpretMove(const std::shared_ptr<ASTNode>& node) {
    std::string source = node->getChild(0)->evaluate();
    std::string destination = node->getChild(1)->evaluate();
    std::cout << "MOVE file from " << source << " to " << destination << std::endl;

    // Using filesystem for moving files
    std::filesystem::rename(source, destination);
}

// COPY
void Interpreter::interpretCopy(const std::shared_ptr<ASTNode>& node) {
    std::string source = node->getChild(0)->evaluate();
    std::string destination = node->getChild(1)->evaluate();
    std::cout << "COPY file from " << source << " to " << destination << std::endl;

    // Using filesystem for copying files
    std::filesystem::copy(source, destination);
}

// FIND
void Interpreter::interpretFind(const std::shared_ptr<ASTNode>& node) {
    std::string searchTerm = node->getChild(0)->evaluate();
    std::string fileName = node->getChild(1)->evaluate();
    std::cout << "FIND term \"" << searchTerm << "\" in file: " << fileName << std::endl;

    // Implement find logic here
    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    std::string line;
    size_t lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        if (line.find(searchTerm) != std::string::npos) {
            std::cout << "Found term at line " << lineNumber << ": " << line << std::endl;
        }
    }
}
// Variables for managing recording and playback state
bool isRecording = false;
bool isPlaying = false;
sf::SoundBufferRecorder recorder;
sf::SoundBuffer buffer;
sf::Sound sound;
int currentVolume = 100; // Volume level from 0 to 100

// STOP
void Interpreter::interpretStop(const std::shared_ptr<ASTNode>& node) {
    std::cout << "STOP command invoked." << std::endl;
    stopRecording();
    stopPlayback();
}

void Interpreter::stopRecording() {
    if (isRecording) {
        recorder.stop();
        std::cout << "Recording stopped." << std::endl;
        isRecording = false; // Update state
        // Additional code to handle recorded data or save it
    }
}

void Interpreter::stopPlayback() {
    if (isPlaying) {
        sound.stop();
        std::cout << "Playback stopped." << std::endl;
        isPlaying = false; // Update state
        // Additional code to handle stopping playback
    }
}

// VOLUME
void Interpreter::interpretVolume(const std::shared_ptr<ASTNode>& node) {
    int volumeLevel = std::stoi(node->getChild(0)->evaluate());
    if (volumeLevel < 0) volumeLevel = 0;
    if (volumeLevel > 100) volumeLevel = 100;
    std::cout << "Set VOLUME to: " << volumeLevel << std::endl;
    setVolume(volumeLevel);
}

void Interpreter::setVolume(int volumeLevel) {
    currentVolume = volumeLevel;
    // SFML doesn't support direct volume adjustment; you need to adjust the volume of the Sound object
    if (isPlaying && buffer.getSampleCount() > 0) {
        sound.setVolume(static_cast<float>(currentVolume));
        std::cout << "Volume level set to " << volumeLevel << "%" << std::endl;
    }
}

// MUTE
void Interpreter::interpretMute(const std::shared_ptr<ASTNode>& node) {
    std::cout << "MUTE command invoked." << std::endl;
    muteAudio();
}

void Interpreter::muteAudio() {
    if (isPlaying) {
        sound.setVolume(0); // Set volume to 0 to mute
        std::cout << "Audio muted." << std::endl;
    }
}

// UNMUTE
void Interpreter::interpretUnmute(const std::shared_ptr<ASTNode>& node) {
    std::cout << "UNMUTE command invoked." << std::endl;
    unmuteAudio();
}

void Interpreter::unmuteAudio() {
    if (isPlaying) {
        sound.setVolume(static_cast<float>(currentVolume)); // Restore previous volume level
        std::cout << "Audio unmuted." << std::endl;
    }
}
// RECORD
void Interpreter::interpretRecord(const std::shared_ptr<ASTNode>& node) {
    std::string outputFile = node->getChild(0)->evaluate();
    std::cout << "RECORD audio to file: " << outputFile << std::endl;

    if (isRecording) {
        std::cout << "Already recording. Stop the current recording before starting a new one." << std::endl;
        return;
    }

    // Start recording audio
    if (!recorder.start()) {
        std::cerr << "Failed to start recording." << std::endl;
        return;
    }
    isRecording = true;

    // Record for a fixed duration (e.g., 10 seconds)
    std::this_thread::sleep_for(std::chrono::seconds(10));
    stopRecording(); // Stop recording after the duration

    // Save the recorded data
    if (!buffer.saveToFile(outputFile)) {
        std::cerr << "Failed to save recorded data to file: " << outputFile << std::endl;
    }
}

// STOP_RECORDING
void Interpreter::interpretStopRecording(const std::shared_ptr<ASTNode>& node) {
    std::cout << "STOP_RECORDING command invoked." << std::endl;
    stopRecording();
}

// SAVE
void Interpreter::interpretSave(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "SAVE data to file: " << fileName << std::endl;

    std::ofstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    file << "Saved data"; // Replace with actual data
    file.close();
}

// LOAD
void Interpreter::interpretLoad(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "LOAD data from file: " << fileName << std::endl;

    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    std::string data;
    std::getline(file, data);
    std::cout << "Loaded data: " << data << std::endl;
}

// EXPORT
void Interpreter::interpretExport(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "EXPORT data to file: " << fileName << std::endl;

    std::ofstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    file << "Exported data"; // Replace with actual data
    file.close();
}

// IMPORT
void Interpreter::interpretImport(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "IMPORT data from file: " << fileName << std::endl;

    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    std::string data;
    std::getline(file, data);
    std::cout << "Imported data: " << data << std::endl;
}

// COMPRESS
void Interpreter::interpretCompress(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "COMPRESS file: " << fileName << std::endl;

    std::ifstream file(fileName, std::ios::binary);
    std::string compressedFileName = fileName + ".gz";
    std::ofstream compressedFile(compressedFileName, std::ios::binary);

    if (!file.is_open() || !compressedFile.is_open()) {
        std::cerr << "Failed to open file for compression: " << fileName << std::endl;
        return;
    }

    // Read file data
    std::string data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    uLong sourceLength = data.size();
    uLongf destLength = compressBound(sourceLength);
    std::vector<Bytef> compressedData(destLength);

    // Compress data
    int result = compress(compressedData.data(), &destLength, reinterpret_cast<const Bytef*>(data.data()), sourceLength);
    if (result != Z_OK) {
        std::cerr << "Compression failed: " << result << std::endl;
        return;
    }
    
    compressedFile.write(reinterpret_cast<const char*>(compressedData.data()), destLength);
    file.close();
    compressedFile.close();
}

// MOVE
void Interpreter::interpretMove(const std::shared_ptr<ASTNode>& node) {
    std::string source = node->getChild(0)->evaluate();
    std::string destination = node->getChild(1)->evaluate();
    std::cout << "MOVE file from " << source << " to " << destination << std::endl;

    // Using filesystem for moving files
    std::filesystem::rename(source, destination);
}

// COPY
void Interpreter::interpretCopy(const std::shared_ptr<ASTNode>& node) {
    std::string source = node->getChild(0)->evaluate();
    std::string destination = node->getChild(1)->evaluate();
    std::cout << "COPY file from " << source << " to " << destination << std::endl;

    // Using filesystem for copying files
    std::filesystem::copy(source, destination);
}

// FIND
void Interpreter::interpretFind(const std::shared_ptr<ASTNode>& node) {
    std::string searchTerm = node->getChild(0)->evaluate();
    std::string fileName = node->getChild(1)->evaluate();
    std::cout << "FIND term \"" << searchTerm << "\" in file: " << fileName << std::endl;

    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    std::string line;
    size_t lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        if (line.find(searchTerm) != std::string::npos) {
            std::cout << "Found term at line " << lineNumber << ": " << line << std::endl;
        }
    }
}

// REPLACE
void Interpreter::interpretReplace(const std::shared_ptr<ASTNode>& node) {
    std::string searchTerm = node->getChild(0)->evaluate();
    std::string replaceTerm = node->getChild(1)->evaluate();
    std::string fileName = node->getChild(2)->evaluate();
    std::cout << "REPLACE term \"" << searchTerm << "\" with \"" << replaceTerm << "\" in file: " << fileName << std::endl;

    std::ifstream file(fileName);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << fileName << std::endl;
        return;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string content = buffer.str();
    file.close();

    std::string replacedContent = std::regex_replace(content, std::regex(searchTerm), replaceTerm);

    std::ofstream outFile(fileName);
    if (!outFile.is_open()) {
        std::cerr << "Failed to open file for writing: " << fileName << std::endl;
        return;
    }
    outFile << replacedContent;
    outFile.close();
}

// COMPRESS
void Interpreter::interpretCompress(const std::shared_ptr<ASTNode>& node) {
    std::string fileName = node->getChild(0)->evaluate();
    std::cout << "COMPRESS file: " << fileName << std::endl;

    std::ifstream file(fileName, std::ios::binary);
    std::string compressedFileName = fileName + ".gz";
    std::ofstream compressedFile(compressedFileName, std::ios::binary);

    if (!file.is_open() || !compressedFile.is_open()) {
        std::cerr << "Failed to open file for compression: " << fileName << std::endl;
        return;
    }

    // Read file data
    std::string data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    uLong sourceLength = data.size();
    uLongf destLength = compressBound(sourceLength);
    std::vector<Bytef> compressedData(destLength);

    // Compress data
    int result = compress(compressedData.data(), &destLength, reinterpret_cast<const Bytef*>(data.data()), sourceLength);
    if (result != Z_OK) {
        std::cerr << "Compression failed: " << result << std::endl;
        return;
    }
    
    compressedFile.write(reinterpret_cast<const char*>(compressedData.data()), destLength);
    file.close();
    compressedFile.close();
}
