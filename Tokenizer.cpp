#include "Tokenizer.h"

Token::Token(TokenType type)
{
    this->type = type;
}

Token::Token(TokenType type, string value)
{
    this->type = type;
    this->value = value;
}

TokenType Token::getType(){
    return this->type;
}

string Token::getValue(){
    return this->value;
}

string Token::tokenTypeToString() {
    switch (type) {
        case TokenType::DECLARE:    return "DECLARE";
        case TokenType::AS:         return "AS";
        case TokenType::TYPE:       return "TYPE";
        case TokenType::STRING:     return "STRING";
        case TokenType::EQUAL:      return "EQUAL";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::TNUMBER:    return "TNUMBER";
        case TokenType::NUMBER:     return "NUMBER";
        default: return "UNKNOWN";
    }
}

//Tokenizer functions  ---------------------------------------------------------------

void Tokenizer::printTokens(vector<Token*> tokens){
    for (size_t i = 0; i < tokens.size(); i++)
    {
        cout<<endl<<tokens[i]->tokenTypeToString();
    }
}

//Check whether every single char is digit
bool Tokenizer::isNumb(string str){
    for (size_t i = 0; i < str.size(); i++)
    {
        if (!isdigit(str[i]))
        {
            return false;
        }
    }
    return true;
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
        }
        else if (word == "as")
        {
            tokens.push_back(new Token(TokenType::AS));
            continue;
        }
        else if (word == "=")
        {
            tokens.push_back(new Token(TokenType::EQUAL));
            continue;
        }
        else if (word == "number")
        {
            tokens.push_back(new Token(TokenType::TNUMBER));
            continue;
        } 
        else if (this->isNumb(word))
        {
            tokens.push_back(new Token(TokenType::NUMBER, word));
            continue;
        }
        else
        {
            tokens.push_back(new Token(TokenType::IDENTIFIER, word));
            continue;
        }
        
    }

    printTokens(tokens);
    return tokens;
}