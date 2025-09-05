#include "Parser.h"
#include "Tokenizer.h"

Parser::Parser(/* args */)
{
}

Parser::~Parser()
{
}

bool Parser::match(vector<Token *> &tokens, TokenType type, string *value)
{
    if (tokens[0]->getType() == type)
    {
        if (tokens[0]->getValue() != "")
        {
            *value = tokens[0]->getValue();
        }

        tokens.erase(tokens.begin());
        return true;
    }
    return false;
}

DeclarationNode *Parser::parseDeclaration(vector<Token *> &tokens)
{
    string identifier;
    string value;
    PrimaryType type;

    if (!match(tokens, TokenType::DECLARE))
        return nullptr;
    if (!match(tokens, TokenType::IDENTIFIER, &identifier))
        return nullptr;
    if (!match(tokens, TokenType::EQUAL))
        return nullptr;
    // TODO: Not only number
    if (!match(tokens, TokenType::NUMBER, &value))
        return nullptr;
    if (!match(tokens, TokenType::AS))
        return nullptr;
    if (!match(tokens, TokenType::TNUMBER))
        return nullptr;

        //return number as default for testing
    return new DeclarationNode(identifier, PrimaryType::NUMB, value);
}

ASTNode *Parser::parseStatement(vector<Token *> &tokens)
{
    switch (tokens[0]->getType())
    {
    case TokenType::DECLARE:
    {
        ASTNode *node = parseDeclaration(tokens);
        return node;
        break;
    }

    default:
        break;
    }
}

ASTNode *Parser::tokenToAST(vector<Token *> tokens)
{
    // start node
    ASTNode *programNode = new ASTNode(NodeType::PROGRAM);
    while (tokens.size() > 0)
    {
        programNode->addChild(parseStatement(tokens));
    }

    return programNode;
}