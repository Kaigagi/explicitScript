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

<<<<<<< HEAD
TokenType Token::getType()
{
    return this->type;
}

string Token::getValue()
{
    return this->value;
}

std::string Token::tokenTypeToString()
{
    switch (type)
    {
        case TokenType::DECLARE:       return "DECLARE";
        case TokenType::AS:            return "AS";
        case TokenType::TYPE:          return "TYPE";
        case TokenType::STRING:        return "STRING";
        case TokenType::EQUAL:         return "EQUAL";
        case TokenType::IDENTIFIER:    return "IDENTIFIER";
        case TokenType::TNUMBER:       return "TNUMBER";
        case TokenType::NUMBER:        return "NUMBER";
        case TokenType::AND:           return "AND";
        case TokenType::OR:            return "OR";
        case TokenType::LESS:          return "LESS";
        case TokenType::GREATER:       return "GREATER";
        case TokenType::EQLESS:        return "EQLESS";
        case TokenType::EQGREATER:     return "EQGREATER";
        case TokenType::NOEQUAL:       return "NOEQUAL";
        case TokenType::PLUS:          return "PLUS";
        case TokenType::MINUS:         return "MINUS";
        case TokenType::MULTI:         return "MULTI";
        case TokenType::DIVID:         return "DIVID";
        case TokenType::EXCLAMATION:   return "EXCLAMATION";
        case TokenType::NEWLINE:       return "NEWLINE"; 
        default:                        return "UNKNOWN";
    }
}

// Tokenizer functions  ---------------------------------------------------------------

void Tokenizer::printTokens(vector<Token *> tokens)
{
    for (size_t i = 0; i < tokens.size(); i++)
    {
        cout << endl
             << tokens[i]->tokenTypeToString();
    }
}

// Check whether every single char is digit
bool Tokenizer::isNumb(string str)
{
=======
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
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
    for (size_t i = 0; i < str.size(); i++)
    {
        if (!isdigit(str[i]))
        {
            return false;
        }
    }
    return true;
}

<<<<<<< HEAD
bool Tokenizer::isString(const string &str)
{
    // A valid string must have at least two characters and start/end with "
    return str.size() >= 2 && str.front() == '"' && str.back() == '"';
}

vector<Token *> Tokenizer::tokenize(string input)
{
    std::istringstream iss(input);
    std::string word;
    vector<Token *> tokens;

    while (iss >> word)
    {
        if (word == "declare")
        {
            tokens.push_back(new Token(TokenType::DECLARE));
=======
vector<Token*> Tokenizer::tokenize(string input){
    std::istringstream iss(input);
    std::string word;
    vector<Token*> tokens;

    while (iss >> word) {
        if (word == "declare")
        {
            tokens.push_back(new Token(TokenType::DECLARE));
            continue;
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
        }
        else if (word == "as")
        {
            tokens.push_back(new Token(TokenType::AS));
<<<<<<< HEAD
=======
            continue;
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
        }
        else if (word == "=")
        {
            tokens.push_back(new Token(TokenType::EQUAL));
<<<<<<< HEAD
        }
        else if (word == "+")
        {
            tokens.push_back(new Token(TokenType::PLUS));
        }
        else if (word == "-")
        {
            tokens.push_back(new Token(TokenType::MINUS));
        }
        else if (word == "*")
        {
            tokens.push_back(new Token(TokenType::MULTI));
        }
        else if (word == "/")
        {
            tokens.push_back(new Token(TokenType::DIVID));
        }
        else if (word == "<")
        {
            tokens.push_back(new Token(TokenType::LESS));
        }
        else if (word == ">")
        {
            tokens.push_back(new Token(TokenType::GREATER));
        }
        else if (word == "<=")
        {
            tokens.push_back(new Token(TokenType::EQLESS));
        }
        else if (word == ">=")
        {
            tokens.push_back(new Token(TokenType::EQGREATER));
        }
        else if (word == "!=")
        {
            tokens.push_back(new Token(TokenType::NOEQUAL));
        }
        else if (word == "!")
        {
            tokens.push_back(new Token(TokenType::EXCLAMATION));
        }
        else if (word == "and")
        {
            tokens.push_back(new Token(TokenType::AND));
        }
        else if (word == "or")
        {
            tokens.push_back(new Token(TokenType::OR));
=======
            continue;
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
        }
        else if (word == "number")
        {
            tokens.push_back(new Token(TokenType::TNUMBER));
<<<<<<< HEAD
        } else if (word == "string")
        {
            tokens.push_back(new Token(TokenType::TSTRING));
        }
        else if (this->isNumb(word))
        {
            tokens.push_back(new Token(TokenType::NUMBER, word));
        }
        else if (this->isString(word))
        {
            tokens.push_back(new Token(TokenType::STRING, word));
        } 
        else if (word == "\\n") 
        {
            tokens.push_back(new Token(TokenType::NEWLINE));
=======
            continue;
        } 
        else if (this->isNumb(word))
        {
            tokens.push_back(new Token(TokenType::NUMBER, word));
            continue;
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
        }
        else
        {
            tokens.push_back(new Token(TokenType::IDENTIFIER, word));
<<<<<<< HEAD
        }
=======
            continue;
        }
        
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
    }

    printTokens(tokens);
    return tokens;
}