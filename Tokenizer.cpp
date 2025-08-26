#include "Tokenizer.h"

enum class TokenType{
    DECLARE,
    AS,
    TYPE,
    STRING,
    EQUAL,
    IDENTIFIER
};

Token::Token(TokenType type)
{
    this->type = type;
}

string Token::tokenTypeToString() {
    switch(this->type) {
        case TokenType::DECLARE: return "DECLARE";
        case TokenType::AS:      return "AS";
        case TokenType::TYPE:    return "TYPE";
        case TokenType::STRING:  return "STRING";
        case TokenType::EQUAL:  return "EQUAL";
        default:                 return "UNKNOWN";
    }
}

void Tokenizer::printTokens(vector<Token*> tokens){
    for (size_t i = 0; i < tokens.size(); i++)
    {
        cout<<endl<<tokens[i]->tokenTypeToString();
    }
}

vector<Token*> Tokenizer::tokenize(string input){
    std::istringstream iss(input);
    std::string word;
    vector<Token*> tokens;

    while (iss >> word) {
        if (word == "declare")
        {
            tokens.push_back(new Token(TokenType::DECLARE));
            continue;
        } else
        {
            tokens.push_back(new Token(TokenType::IDENTIFIER));
        }
        
    }

    printTokens(tokens);
    return tokens;
}