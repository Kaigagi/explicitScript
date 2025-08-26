#pragma once

#include "ASTNode.h"
#include "Tokenizer.h"
#include <vector>

//parser to parse texts into AST tree
class Parser
{
private:
    /* data */
public:
    Parser(/* args */);
    ~Parser();

    ASTNode* parseStatement(vector<Token*> &tokens);
    ASTNode* parseDeclaration(vector<Token*> &tokens);
    ASTNode* tokenToAST(vector<Token*> tokens);
};