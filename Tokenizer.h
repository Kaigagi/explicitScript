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
    TSTRING,
    EQUAL,
    IDENTIFIER,
    TNUMBER,
    NUMBER,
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
    EXCLAMATION,
    //Phase 2 - If, Assignment and Print
    IF,
    DO,
    LCURBRACE,
    RCURBRACE,
    PRINT,
    DOUBLEEQUAL
};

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
    string tokenTypeToLexeme();
};

//Used to turn raw text into tokens on the word basis for parser to process by removing whitespaces
class Tokenizer
{
private:
    /* data */
public:
    //Tokenize - get the .exp content as input
    vector<Token*> tokenize(string input);
    void printTokens(vector<Token*> tokens);

    //Check if the string number
    bool isNumb(string str);
    //Check if the string is string with ""
    bool isString(const string &str);
};



