/**
 * @file lexer.h
 * @brief Tokenizer for EasiScript source code.
 * @copyright 2025 PulsewaveSoftware
 * @license MIT
 * @section usage Usage
 *   Used internally by the EasiScript interpreter to tokenize source code.
 */
#ifndef LEXER_H
#define LEXER_H

#include <string>

/**
 * @enum TokenType
 * @brief Types of tokens recognized by the lexer.
 */
enum class TokenType {
    IDENTIFIER, NUMBER, STRING, KEYWORD, OPERATOR, END_OF_FILE  , 
};

/**
 * @enum Keyword
 * @brief Supported keywords in EasiScript.
 */
// Define tokens for various operations and keywords
enum class Keyword {
    

 PRINT,  DISPLAY, SAY, SHOW, SET, ASSIGN, SUM, ADD, SUBTRACT, TIMES, MULTIPLY, DIVIDE, MOD, INCREMENT, DECREMENT, AND, OR, NOT, EQUAL, GREATER, LESS, GREATER_OR_EQUAL, LESS_OR_EQUAL,

 IF, ELSE, ELIF, ENDIF, SWITCH, CASE, DEFAULT, ENDCASE, WHILE, FOR, LOOP, DO, UNTIL, BREAK, CONTINUE, FUNCTION, ENDFUNCTION, RETURN, CALL, DEF,

 LIST, APPEND, INSERT, REMOVE, POP, SLICE, LENGTH, INDEX, SORT, REVERSE, DICT, SET_KEY, GET_KEY, REMOVE_KEY, HAS_KEY, KEYS, VALUES, ITEMS,

 OPEN, READ, WRITE, CLOSE, DELETE, RENAME, EXISTS, INPUT, OUTPUT, READLINE, WRITELINE, CLEAR, TRY, EXCEPT, FINALLY, RAISE, ASSERT, SQRT, POW, ABS, MIN, MAX, ROUND, CEIL, FLOOR, RANDOM,

 CONCAT, SPLIT, REPLACE, SUBSTRING, UPPER, LOWER, STRIP, STARTSWITH, ENDSWITH, NOW, TODAY, TIMESTAMP, FORMAT_DATE, PARSE_DATE, SLEEP, EXECUTE, RUN, SHELL, EXIT, CLEAR_SCREEN, PAUSE,

 DEBUG, LOG, TRACE, INSPECT, PROFILE, CONNECT, DISCONNECT, SEND, RECEIVE, PING, THREAD, LOCK, UNLOCK, SIGNAL, WAIT, NOTIFY, DRAW, RENDER, UPDATE, SET_COLOR, SET_FONT, SHOW_MESSAGE, HIDE_MESSAGE, NOOP, ALIAS, DEFINE, INCLUDE, REQUIRE, IMPORT, EXPORT, NAMESPACE,
};

/**
 * @struct Token
 * @brief Represents a token produced by the lexer.
 */
// Structure for holding token information
                       
struct Token {
    /**
     * @brief The type of the token.
     */
    TokenType type;
    /**
     * @brief The value of the token.
     */
    std::string value;
};


/**
 * @class Lexer
 * @brief Tokenizes EasiScript source code into tokens for parsing.
 */
class Lexer {
public:
    /**
     * @brief Constructs a Lexer with the given source code.
     * @param source The source code to tokenize.
     */
    Lexer(const std::string& source) : source(source), currentPos(0), currentChar(source.empty() ? '\0' : source[0]) {}

    /**
     * @brief Returns the next token from the source code.
     * @return The next Token.
     */
    Token nextToken();



private:

    std::string source;
    size_t currentPos;
    char currentChar;

    void advance();
    void skipWhitespace();
    Token handleKeywords(const std::string& value);
    Token handleNumber();
    Token handleString();
    Token handleIdentifier();
    Token handleOperator();
};




#endif // LEXER_H
//lexer heade end