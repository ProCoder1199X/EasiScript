/**
 * @file lexer.cpp
 * @brief Implementation of the Lexer class for EasiScript.
 * @copyright 2025 PulsewaveSoftware
 * @license MIT
 * @section usage Usage
 *   Implements the tokenization logic for EasiScript source code.
 */
#include "lexer.h"
#include <cctype>
#include <unordered_map>


class Lexer {
public:
    Token nextToken();


private:
    char currentChar;
    std::string source;
    std::size_t currentPos = 0;
    void advance();
    void skipWhitespace();
    Token handleKeywords(const std::string& value);
    Token handleNumber();
    Token handleString();
    Token handleIdentifier();
    Token handleOperator();


    // Move the keyword map to static
    
  static const std::unordered_map<std::string, Keyword> keywords;


};

// Initialize the keyword map
const std::unordered_map<std::string, Keyword> Lexer::keywords = {
    {"print", Keyword::PRINT},
    {"display", Keyword::DISPLAY},
    {"say", Keyword::SAY},
    {"show", Keyword::SHOW},
    {"set", Keyword::SET},
    {"assign", Keyword::ASSIGN},
    {"sum", Keyword::SUM},
    {"add", Keyword::ADD},
    {"subtract", Keyword::SUBTRACT},
    {"times", Keyword::TIMES},
    {"multiply", Keyword::MULTIPLY},
    {"divide", Keyword::DIVIDE},
    {"mod", Keyword::MOD},
    {"increment", Keyword::INCREMENT},
    {"decrement", Keyword::DECREMENT},
    {"and", Keyword::AND},
    {"or", Keyword::OR},
    {"not", Keyword::NOT},
    {"equal", Keyword::EQUAL},
    {"greater", Keyword::GREATER},
    {"less", Keyword::LESS},
    {"greater_or_equal", Keyword::GREATER_OR_EQUAL},
    {"less_or_equal", Keyword::LESS_OR_EQUAL},
    {"if", Keyword::IF},
    {"else", Keyword::ELSE},
    {"elif", Keyword::ELIF},
    {"endif", Keyword::ENDIF},
    {"switch", Keyword::SWITCH},
    {"case", Keyword::CASE},
    {"default", Keyword::DEFAULT},
    {"endcase", Keyword::ENDCASE},
    {"while", Keyword::WHILE},
    {"for", Keyword::FOR},
    {"loop", Keyword::LOOP},
    {"do", Keyword::DO},
    {"until", Keyword::UNTIL},
    {"break", Keyword::BREAK},
    {"continue", Keyword::CONTINUE},
    {"function", Keyword::FUNCTION},
    {"endfunction", Keyword::ENDFUNCTION},
    {"return", Keyword::RETURN},
    {"call", Keyword::CALL},
    {"def", Keyword::DEF},
    {"list", Keyword::LIST},
    {"append", Keyword::APPEND},
    {"insert", Keyword::INSERT},
    {"remove", Keyword::REMOVE},
    {"pop", Keyword::POP},
    {"slice", Keyword::SLICE},
    {"length", Keyword::LENGTH},
    {"index", Keyword::INDEX},
    {"sort", Keyword::SORT},
    {"reverse", Keyword::REVERSE},
    {"dict", Keyword::DICT},
    {"set_key", Keyword::SET_KEY},
    {"get_key", Keyword::GET_KEY},
    {"remove_key", Keyword::REMOVE_KEY},
    {"has_key", Keyword::HAS_KEY},
    {"keys", Keyword::KEYS},
    {"values", Keyword::VALUES},
    {"items", Keyword::ITEMS},
    {"open", Keyword::OPEN},
    {"read", Keyword::READ},
    {"write", Keyword::WRITE},
    {"close", Keyword::CLOSE},
    {"delete", Keyword::DELETE},
    {"rename", Keyword::RENAME},
    {"exists", Keyword::EXISTS},
    {"input", Keyword::INPUT},
    {"output", Keyword::OUTPUT},
    {"readline", Keyword::READLINE},
    {"writeline", Keyword::WRITELINE},
    {"clear", Keyword::CLEAR},
    {"try", Keyword::TRY},
    {"except", Keyword::EXCEPT},
    {"finally", Keyword::FINALLY},
    {"raise", Keyword::RAISE},
    {"assert", Keyword::ASSERT},
    {"sqrt", Keyword::SQRT},
    {"pow", Keyword::POW},
    {"abs", Keyword::ABS},
    {"min", Keyword::MIN},
    {"max", Keyword::MAX},
    {"round", Keyword::ROUND},
    {"ceil", Keyword::CEIL},
    {"floor", Keyword::FLOOR},
    {"random", Keyword::RANDOM},
    {"concat", Keyword::CONCAT},
    {"split", Keyword::SPLIT},
    {"replace", Keyword::REPLACE},
    {"substring", Keyword::SUBSTRING},
    {"upper", Keyword::UPPER},
    {"lower", Keyword::LOWER},
    {"strip", Keyword::STRIP},
    {"startswith", Keyword::STARTSWITH},
    {"endswith", Keyword::ENDSWITH},
    {"now", Keyword::NOW},
    {"today", Keyword::TODAY},
    {"timestamp", Keyword::TIMESTAMP},
    {"format_date", Keyword::FORMAT_DATE},
    {"parse_date", Keyword::PARSE_DATE},
    {"sleep", Keyword::SLEEP},
    {"execute", Keyword::EXECUTE},
    {"run", Keyword::RUN},
    {"shell", Keyword::SHELL},
    {"exit", Keyword::EXIT},
    {"clear_screen", Keyword::CLEAR_SCREEN},
    {"pause", Keyword::PAUSE},
    {"debug", Keyword::DEBUG},
    {"log", Keyword::LOG},
    {"trace", Keyword::TRACE},
    {"inspect", Keyword::INSPECT},
    {"profile", Keyword::PROFILE},
    {"connect", Keyword::CONNECT},
    {"disconnect", Keyword::DISCONNECT},
    {"send", Keyword::SEND},
    {"receive", Keyword::RECEIVE},
    {"ping", Keyword::PING},
    {"thread", Keyword::THREAD},
    {"lock", Keyword::LOCK},
    {"unlock", Keyword::UNLOCK},
    {"signal", Keyword::SIGNAL},
    {"wait", Keyword::WAIT},
    {"notify", Keyword::NOTIFY},
    {"draw", Keyword::DRAW},
    {"render", Keyword::RENDER},
    {"update", Keyword::UPDATE},
    {"clear_screen", Keyword::CLEAR_SCREEN},
    {"set_color", Keyword::SET_COLOR},
    {"set_font", Keyword::SET_FONT},
    {"show_message", Keyword::SHOW_MESSAGE},
    {"hide_message", Keyword::HIDE_MESSAGE},
    {"noop", Keyword::NOOP},
    {"alias", Keyword::ALIAS},
    {"define", Keyword::DEFINE},
    {"include", Keyword::INCLUDE},
    {"require", Keyword::REQUIRE},
    {"import", Keyword::IMPORT},
    {"export", Keyword::EXPORT},
    {"namespace", Keyword::NAMESPACE}
};

// Get the next token from the source string
Token Lexer::nextToken() {
    while (currentChar != '\0') {
        if (std::isspace(currentChar)) {
            skipWhitespace();
            continue;
        }

        if (std::isalpha(currentChar)) {
            std::string identifier;
            while (std::isalnum(currentChar) || currentChar == '_') {
                identifier += currentChar;
                advance();
            }
            return handleKeywords(identifier);
        }

        if (std::isdigit(currentChar)) {
            return handleNumber();
        }

        if (currentChar == '"') {
            return handleString();
        }

        // Handle operators and symbols here
        return handleOperator();
    }

    return { TokenType::END_OF_FILE, "" };
}

// Move to the next character in the source string
void Lexer::advance() {
    currentPos++;
    currentChar = currentPos >= source.length() ? '\0' : source[currentPos];
}

// Skip whitespace characters
void Lexer::skipWhitespace() {
    while (std::isspace(currentChar)) {
        advance();
    }
}

// Handle keywords and return appropriate token
Token Lexer::handleKeywords(const std::string& value) {
    auto it = keywords.find(value);
    if (it != keywords.end()) {
        return { TokenType::KEYWORD, value };
    }
    return { TokenType::IDENTIFIER, value };
}

// Handle number tokens
Token Lexer::handleNumber() {
    std::string number;
    while (std::isdigit(currentChar)) {
        number += currentChar;
        advance();
    }
    return { TokenType::NUMBER, number };
}

// Handle string tokens
Token Lexer::handleString() {
    advance(); // Skip the opening quote
    std::string strValue;
    while (currentChar != '"' && currentChar != '\0') {
        strValue += currentChar;
        advance();
    }
    advance(); // Skip the closing quote
    return { TokenType::STRING, strValue };
}

// Handle operators and symbols
Token Lexer::handleOperator() {
    std::string op(1, currentChar);
    advance();
    return { TokenType::OPERATOR, op };
}

//end
