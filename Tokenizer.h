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
};

//Token is similar to a linked list for unlimited size 
class Token
{
private:
    TokenType type;
public:
    Token(TokenType type);
    string tokenTypeToString();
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



