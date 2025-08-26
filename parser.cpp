#include "Parser.h"
#include "Tokenizer.h"

Parser::Parser(/* args */)
{
}

Parser::~Parser()
{
}

ASTNode* Parser::parseDeclaration(vector<Token*> &tokens){
    
}

ASTNode* Parser::parseStatement(vector<Token*> &tokens){
    switch (tokens[0]->getType())
    {
    case TokenType::DECLARE:
        ASTNode* node = parseDeclaration(tokens);
        break;
    
    default:
        break;
    }
    
}

ASTNode* Parser::tokenToAST(vector<Token*> tokens){
    //start node
    ASTNode* programNode = new ASTNode(NodeType::PROGRAM);
    while (tokens.size() > 0)
    {
        programNode->addChild(parseStatement(tokens));
    }
    
}