/**
 * @file parser.h
 * @brief Declaration of the Parser class for EasiScript.
 * @copyright 2025 PulsewaveSoftware
 * @license MIT
 * @section usage Usage
 *   Used internally by the EasiScript interpreter to parse source code into an AST.
 */
#ifndef PARSER_H
#define PARSER_H

#include "lexer.cpp"
#include "ASTNode.cpp"
#include <string>
#include <memory>
#include <vector>

/**
 * @class Parser
 * @brief Parses EasiScript source code into an abstract syntax tree (AST).
 */
class Parser {
public:
    /**
     * @brief Constructs a Parser with the given source code.
     * @param source The EasiScript source code to parse.
     */
    Parser(const std::string& source);

    /**
     * @brief Parses the source code and returns the root AST node.
     * @return Root node of the parsed AST.
     */
    std::shared_ptr<ASTNode> parse();

    /**
     * @brief Consumes the current token if it matches the expected type.
     * @param expectedType The expected token type.
     */
    void consume(TokenType expectedType);

private:
    Lexer lexer;               ///< Lexer for tokenizing the input
    Token currentToken;        ///< Current token being processed

    // Parsing methods for various statements and expressions
    std::shared_ptr<ASTNode> parseStatement();
    std::shared_ptr<ASTNode> parsePrint();
    std::shared_ptr<ASTNode> parseDisplay();
    std::shared_ptr<ASTNode> parseSay();
    std::shared_ptr<ASTNode> parseShow();
    std::shared_ptr<ASTNode> parseAssignment();
    std::shared_ptr<ASTNode> parseArithmetic();
    std::shared_ptr<ASTNode> parseLogical();
    std::shared_ptr<ASTNode> parseConditional();
    std::shared_ptr<ASTNode> parseLoop();
    std::shared_ptr<ASTNode> parseFunction();
    std::shared_ptr<ASTNode> parseList();
    std::shared_ptr<ASTNode> parseDict();
    std::shared_ptr<ASTNode> parseFileHandling();
    std::shared_ptr<ASTNode> parseIO();
    std::shared_ptr<ASTNode> parseErrorHandling();
    std::shared_ptr<ASTNode> parseMath();
    std::shared_ptr<ASTNode> parseString();
    std::shared_ptr<ASTNode> parseDateTime();
    std::shared_ptr<ASTNode> parseSystem();
    std::shared_ptr<ASTNode> parseDebugging();
    std::shared_ptr<ASTNode> parseNetworking();
    std::shared_ptr<ASTNode> parseAdvanced();
    std::shared_ptr<ASTNode> parseGraphics();
    std::shared_ptr<ASTNode> parseMiscellaneous();

    // General parsing methods
    std::shared_ptr<ASTNode> parseExpression();
    std::shared_ptr<ASTNode> parseIdentifier();
    std::vector<std::shared_ptr<ASTNode>> parseParameterList();

    // Token handling methods
    void advanceToken();             // Move to the next token
    Token nextToken();               // Retrieve the next token without consuming it
    Token getCurrentToken() const;   // Get the current token (read-only)
};

#endif // PARSER_H
