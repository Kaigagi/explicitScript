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

    bool match(vector<Token*> &tokens, TokenType type, string* value = nullptr);
    ASTNode* parseStatement(vector<Token*> &tokens);
    DeclarationNode* parseDeclaration(vector<Token*> &tokens);
    ASTNode* tokenToAST(vector<Token*> tokens);
};