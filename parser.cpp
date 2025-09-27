/**
 * @file parser.cpp
 * @brief Implementation of the Parser class for EasiScript.
 * @copyright 2025 PulsewaveSoftware
 * @license MIT
 * @section usage Usage
 *   Implements the parsing logic for EasiScript source code.
 */
#include "parser.h"
#include "lexer.h"
#include <stdexcept>
#include <memory>
#include <vector>

// Constructor
Parser::Parser(const std::string& source) : lexer(source), currentToken(lexer.getNextToken()) {}

// Main parsing function
std::shared_ptr<ASTNode> Parser::parseStatement() {
    switch (currentToken.type) {
        case TokenType::PRINT:
            return parsePrint();
        case TokenType::DISPLAY:
            return parseDisplay();
        case TokenType::SAY:
            return parseSay();
        case TokenType::SHOW:
            return parseShow();
        case TokenType::SET:
        case TokenType::ASSIGN:
            return parseAssignment();
        case TokenType::ADD:
        case TokenType::SUBTRACT:
        case TokenType::MULTIPLY:
        case TokenType::DIVIDE:
        case TokenType::MOD:
        case TokenType::INCREMENT:
        case TokenType::DECREMENT:
            return parseArithmetic();
        case TokenType::AND:
        case TokenType::OR:
        case TokenType::NOT:
        case TokenType::EQUAL:
        case TokenType::GREATER:
        case TokenType::LESS:
        case TokenType::GREATER_OR_EQUAL:
        case TokenType::LESS_OR_EQUAL:
            return parseLogical();
        case TokenType::IF:
        case TokenType::ELSE:
        case TokenType::ELIF:
        case TokenType::ENDIF:
            return parseConditional();
        case TokenType::WHILE:
        case TokenType::FOR:
        case TokenType::LOOP:
        case TokenType::DO:
        case TokenType::UNTIL:
        case TokenType::BREAK:
        case TokenType::CONTINUE:
            return parseLoop();
        case TokenType::FUNCTION:
        case TokenType::ENDFUNCTION:
        case TokenType::RETURN:
        case TokenType::CALL:
        case TokenType::DEF:
            return parseFunction();
        case TokenType::LIST:
        case TokenType::APPEND:
        case TokenType::INSERT:
        case TokenType::REMOVE:
        case TokenType::POP:
        case TokenType::SLICE:
        case TokenType::LENGTH:
        case TokenType::INDEX:
        case TokenType::SORT:
        case TokenType::REVERSE:
            return parseList();
        case TokenType::DICT:
        case TokenType::SET_KEY:
        case TokenType::GET_KEY:
        case TokenType::REMOVE_KEY:
        case TokenType::HAS_KEY:
        case TokenType::KEYS:
        case TokenType::VALUES:
        case TokenType::ITEMS:
            return parseDict();
        case TokenType::OPEN:
        case TokenType::READ:
        case TokenType::WRITE:
        case TokenType::CLOSE:
        case TokenType::DELETE:
        case TokenType::RENAME:
        case TokenType::EXISTS:
            return parseFileHandling();
        case TokenType::INPUT:
        case TokenType::OUTPUT:
        case TokenType::READLINE:
        case TokenType::WRITELINE:
        case TokenType::CLEAR:
            return parseIO();
        case TokenType::TRY:
        case TokenType::EXCEPT:
        case TokenType::FINALLY:
        case TokenType::RAISE:
        case TokenType::ASSERT:
            return parseErrorHandling();
        case TokenType::SQRT:
        case TokenType::POW:
        case TokenType::ABS:
        case TokenType::MIN:
        case TokenType::MAX:
        case TokenType::ROUND:
        case TokenType::CEIL:
        case TokenType::FLOOR:
        case TokenType::RANDOM:
            return parseMath();
        case TokenType::CONCAT:
        case TokenType::SPLIT:
        case TokenType::REPLACE:
        case TokenType::SUBSTRING:
        case TokenType::UPPER:
        case TokenType::LOWER:
        case TokenType::STRIP:
        case TokenType::STARTSWITH:
        case TokenType::ENDSWITH:
            return parseString();
        case TokenType::NOW:
        case TokenType::TODAY:
        case TokenType::TIMESTAMP:
        case TokenType::FORMAT_DATE:
        case TokenType::PARSE_DATE:
        case TokenType::SLEEP:
            return parseDateTime();
        case TokenType::EXECUTE:
        case TokenType::RUN:
        case TokenType::SHELL:
        case TokenType::EXIT:
        case TokenType::CLEAR_SCREEN:
        case TokenType::PAUSE:
            return parseSystem();
        case TokenType::DEBUG:
        case TokenType::LOG:
        case TokenType::TRACE:
        case TokenType::INSPECT:
        case TokenType::PROFILE:
            return parseDebugging();
        case TokenType::CONNECT:
        case TokenType::DISCONNECT:
        case TokenType::SEND:
        case TokenType::RECEIVE:
        case TokenType::PING:
            return parseNetworking();
        case TokenType::THREAD:
        case TokenType::LOCK:
        case TokenType::UNLOCK:
        case TokenType::SIGNAL:
        case TokenType::WAIT:
        case TokenType::NOTIFY:
            return parseAdvanced();
        case TokenType::DRAW:
        case TokenType::RENDER:
        case TokenType::UPDATE:
        case TokenType::CLEAR_SCREEN:
        case TokenType::SET_COLOR:
        case TokenType::SET_FONT:
        case TokenType::SHOW_MESSAGE:
        case TokenType::HIDE_MESSAGE:
            return parseGraphics();
        case TokenType::NOOP:
        case TokenType::ALIAS:
        case TokenType::DEFINE:
        case TokenType::INCLUDE:
        case TokenType::REQUIRE:
        case TokenType::IMPORT:
        case TokenType::EXPORT:
        case TokenType::NAMESPACE:
            return parseMiscellaneous();
        default:
            throw std::runtime_error("Unexpected token: " + currentToken.value);
    }
}

// Parsing implementations

std::shared_ptr<ASTNode> Parser::parsePrint() {
    advanceToken();
    auto expr = parseExpression();
    return std::make_shared<ASTNode>(ASTNode::PRINT, expr);
}

std::shared_ptr<ASTNode> Parser::parseDisplay() {
    advanceToken();
    auto expr = parseExpression();
    return std::make_shared<ASTNode>(ASTNode::DISPLAY, expr);
}

std::shared_ptr<ASTNode> Parser::parseSay() {
    advanceToken();
    auto expr = parseExpression();
    return std::make_shared<ASTNode>(ASTNode::SAY, expr);
}

std::shared_ptr<ASTNode> Parser::parseShow() {
    advanceToken();
    auto expr = parseExpression();
    return std::make_shared<ASTNode>(ASTNode::SHOW, expr);
}

std::shared_ptr<ASTNode> Parser::parseAssignment() {
    advanceToken();
    auto varName = parseIdentifier();
    advanceToken(); // Skip '=' or other operator
    auto value = parseExpression();
    return std::make_shared<ASTNode>(ASTNode::ASSIGN, varName, value);
}

std::shared_ptr<ASTNode> Parser::parseArithmetic() {
    advanceToken();
    auto left = parseExpression();
    auto op = currentToken.type;
    advanceToken();
    auto right = parseExpression();
    return std::make_shared<ASTNode>(op, left, right);
}

std::shared_ptr<ASTNode> Parser::parseLogical() {
    advanceToken();
    auto left = parseExpression();
    auto op = currentToken.type;
    advanceToken();
    auto right = parseExpression();
    return std::make_shared<ASTNode>(op, left, right);
}

std::shared_ptr<ASTNode> Parser::parseConditional() {
    advanceToken();
    auto condition = parseExpression();
    auto thenBranch = parseStatement();
    std::shared_ptr<ASTNode> elseBranch = nullptr;
    if (currentToken.type == TokenType::ELSE) {
        advanceToken();
        elseBranch = parseStatement();
    }
    return std::make_shared<ASTNode>(ASTNode::IF, condition, thenBranch, elseBranch);
}

std::shared_ptr<ASTNode> Parser::parseLoop() {
    advanceToken();
    auto condition = parseExpression();
    auto body = parseStatement();
    return std::make_shared<ASTNode>(ASTNode::WHILE, condition, body);
}

std::shared_ptr<ASTNode> Parser::parseFunction() {
    advanceToken();
    auto funcName = parseIdentifier();
    auto params = parseParameterList();
    auto body = parseStatement();
    return std::make_shared<ASTNode>(ASTNode::FUNCTION, funcName, params, body);
}

std::shared_ptr<ASTNode> Parser::parseList() {
    advanceToken();
    auto listName = parseIdentifier();
    auto op = currentToken.type;
    advanceToken();
    auto value = parseExpression();
    return std::make_shared<ASTNode>(op, listName, value);
}

std::shared_ptr<ASTNode> Parser::parseDict() {
    advanceToken();
    auto dictName = parseIdentifier();
    auto op = currentToken.type;
    advanceToken();
    auto key = parseExpression();
    auto value = parseExpression();
    return std::make_shared<ASTNode>(op, dictName, key, value);
}

std::shared_ptr<ASTNode> Parser::parseFileHandling() {
    advanceToken();
    auto fileName = parseExpression();
    auto op = currentToken.type;
    advanceToken(); // Skip operator
    return std::make_shared<ASTNode>(op, fileName);
}

std::shared_ptr<ASTNode> Parser::parseIO() {
    advanceToken();
    auto ioOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(ioOp, value);
}

std::shared_ptr<ASTNode> Parser::parseErrorHandling() {
    advanceToken();
    auto errorOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(errorOp, value);
}

std::shared_ptr<ASTNode> Parser::parseMath() {
    advanceToken();
    auto mathOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(mathOp, value);
}

std::shared_ptr<ASTNode> Parser::parseString() {
    advanceToken();
    auto stringOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(stringOp, value);
}

std::shared_ptr<ASTNode> Parser::parseDateTime() {
    advanceToken();
    auto dateTimeOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(dateTimeOp, value);
}

std::shared_ptr<ASTNode> Parser::parseSystem() {
    advanceToken();
    auto systemOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(systemOp, value);
}

std::shared_ptr<ASTNode> Parser::parseDebugging() {
    advanceToken();
    auto debugOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(debugOp, value);
}

std::shared_ptr<ASTNode> Parser::parseNetworking() {
    advanceToken();
    auto networkOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(networkOp, value);
}

std::shared_ptr<ASTNode> Parser::parseAdvanced() {
    advanceToken();
    auto advancedOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(advancedOp, value);
}

std::shared_ptr<ASTNode> Parser::parseGraphics() {
    advanceToken();
    auto graphicOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(graphicOp, value);
}

std::shared_ptr<ASTNode> Parser::parseMiscellaneous() {
    advanceToken();
    auto miscOp = currentToken.type;
    auto value = parseExpression();
    return std::make_shared<ASTNode>(miscOp, value);
}

// Parses a single expression
std::shared_ptr<ASTNode> Parser::parseExpression() {
    if (currentToken.type == TokenType::NUMBER || 
        currentToken.type == TokenType::STRING ||
        currentToken.type == TokenType::IDENTIFIER) {
        
        auto node = std::make_shared<ASTNode>(ASTNode::EXPRESSION, currentToken.value);
        advanceToken(); // Consume the token
        return node;
    }

    throw std::runtime_error("Expected an expression, got: " + currentToken.value);
}

// Parses an identifier (variable name, function name, etc.)
std::shared_ptr<ASTNode> Parser::parseIdentifier() {
    if (currentToken.type == TokenType::IDENTIFIER) {
        auto node = std::make_shared<ASTNode>(ASTNode::IDENTIFIER, currentToken.value);
        advanceToken(); // Consume the token
        return node;
    }

    throw std::runtime_error("Expected an identifier, got: " + currentToken.value);
}

// Parses a list of parameters enclosed in parentheses
std::vector<std::shared_ptr<ASTNode>> Parser::parseParameterList() {
    std::vector<std::shared_ptr<ASTNode>> params;

    consume(TokenType::LPAREN); // Consume the opening parenthesis

    while (currentToken.type != TokenType::RPAREN) {
        params.push_back(parseExpression());

        if (currentToken.type == TokenType::COMMA) {
            advanceToken(); // Consume the comma
        } else if (currentToken.type == TokenType::RPAREN) {
            break; // End of parameter list
        } else {
            throw std::runtime_error("Expected comma or closing parenthesis, got: " + currentToken.value);
        }
    }

    consume(TokenType::RPAREN); // Consume the closing parenthesis

    return params;
}

// Advances to the next token in the input stream
void Parser::advanceToken() {
    currentToken = lexer.getNextToken();
}

