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
    ExpressionNode* parseExpression(vector<Token*> &tokens);
    ExpressionNode* parseOrExpression(vector<Token*> &tokens);
    ExpressionNode* parseAndExpression(vector<Token*> &tokens);
    ExpressionNode* parseEqualExpression(vector<Token*> &tokens);
    ExpressionNode* parseRelationalExpression(vector<Token*> &tokens);
    ExpressionNode* parseAdditiveExpression(vector<Token*> &tokens);
    ExpressionNode* parseMultiExpression(vector<Token*> &tokens);
    ExpressionNode* parseUnaryExpression(vector<Token*> &tokens);
    ASTNode* tokenToAST(vector<Token*> tokens);
};