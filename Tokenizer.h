#pragma once
#include <iostream>
#include <vector>
#include <sstream>
#include <string>
using namespace std;

enum class TokenType{
    DECLARE,
    AS,
    TYPE,
    STRING,
<<<<<<< HEAD
    TSTRING,
=======
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
    EQUAL,
    IDENTIFIER,
    TNUMBER,
    NUMBER,
<<<<<<< HEAD
    //After Phase 1 - Declaration
    NEWLINE,
    AND,
    OR,
    LESS,
    GREATER,
    EQLESS,
    EQGREATER,
    NOEQUAL,
    PLUS,
    MINUS,
    MULTI,
    DIVID,
    EXCLAMATION
=======
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
};

//Token is similar to a linked list for unlimited size 
class Token
{
private:
    TokenType type;
    string value;
public:
    Token(TokenType type);
    Token(TokenType type, string value);
    string tokenTypeToString();
    TokenType getType();
    string getValue();
};

class Tokenizer
{
private:
    /* data */
public:
    vector<Token*> tokenize(string input);
    void printTokens(vector<Token*> tokens);
    bool isNumb(string str);
<<<<<<< HEAD
    bool isString(const string &str);
=======
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
};



