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
    EQUAL,
    IDENTIFIER,
    TNUMBER,
    NUMBER,
    //After Phase 1 - Declaration
    NEWLINE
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
};



