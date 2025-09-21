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
        case TokenType::TSTRING:       return "TSTRING";
        case TokenType::EQUAL:         return "EQUAL";
        case TokenType::IDENTIFIER:    return "IDENTIFIER";
        case TokenType::TNUMBER:       return "TNUMBER";
        case TokenType::NUMBER:        return "NUMBER";
        case TokenType::NEWLINE:       return "NEWLINE"; 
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
        case TokenType::IF:            return "IF";
        case TokenType::DO:            return "DO";
        case TokenType::LCURBRACE:     return "LCURBRACE";
        case TokenType::RCURBRACE:     return "RCURBRACE";
        case TokenType::PRINT:         return "PRINT";
        case TokenType::DOUBLEEQUAL:   return "DOUBLEEQUAL";
        default:                       return "UNKNOWN";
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
    for (size_t i = 0; i < str.size(); i++)
    {
        if (!isdigit(str[i]))
        {
            return false;
        }
    }
    return true;
}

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
        }
        else if (word == "as")
        {
            tokens.push_back(new Token(TokenType::AS));
        }
        else if (word == "=")
        {
            tokens.push_back(new Token(TokenType::EQUAL));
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
        else if (word == "==")
        {
            tokens.push_back(new Token(TokenType::DOUBLEEQUAL));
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
        }
        else if (word == "number")
        {
            tokens.push_back(new Token(TokenType::TNUMBER));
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
        else if (word == "if")
        {
            tokens.push_back(new Token(TokenType::IF));
        }
        else if (word == "do")
        {
            tokens.push_back(new Token(TokenType::DO));
        }
        else if (word == "{")
        {
            tokens.push_back(new Token(TokenType::LCURBRACE));
        }
        else if (word == "}")
        {
            tokens.push_back(new Token(TokenType::RCURBRACE));
        }
        else if (word == "print")
        {
            tokens.push_back(new Token(TokenType::PRINT));
        }
        else if (word == "\\n") 
        {
            tokens.push_back(new Token(TokenType::NEWLINE));
        }
        else
        {
            tokens.push_back(new Token(TokenType::IDENTIFIER, word));
        }
    }

    printTokens(tokens);
    return tokens;
}

std::string Token::tokenTypeToLexeme()
{
    switch (type)
    {
        case TokenType::AND:           return "&&";
        case TokenType::OR:            return "||";
        case TokenType::LESS:          return "<";
        case TokenType::GREATER:       return ">";
        case TokenType::EQLESS:        return "<=";
        case TokenType::EQGREATER:     return ">=";
        case TokenType::NOEQUAL:       return "!=";
        case TokenType::DOUBLEEQUAL:   return "==";
        case TokenType::PLUS:          return "+";
        case TokenType::MINUS:         return "-";
        case TokenType::MULTI:         return "*";
        case TokenType::DIVID:         return "/";
        case TokenType::EXCLAMATION:   return "!";
        case TokenType::NEWLINE:       return "\\n";
        default:                       return "<?>"; // unknown token
    }
}