#pragma once

#include "ASTNode.h"
#include "Tokenizer.h"
#include "ExpressionNode.h"
#include "StatementNode.h"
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

    StatementNode* parseStatement(vector<Token*> &tokens);
    DeclarationNode* parseDeclaration(vector<Token*> &tokens);
    IfNode* parseIf(vector<Token*> &tokens);
    AssignmentNode* parseAssignment(vector<Token*> &tokens);
    PrintNode* parsePrint(vector<Token*> &tokens);

    ExpressionNode* parseExpression(vector<Token*> &tokens);
    OrExpressionNode* parseOrExpression(vector<Token*> &tokens);
    AndExpressionNode* parseAndExpression(vector<Token*> &tokens);
    EqualityExpressionNode* parseEqualExpression(vector<Token*> &tokens);
    RelationalExpressionNode* parseRelationalExpression(vector<Token*> &tokens);
    AdditiveExpressionNode* parseAdditiveExpression(vector<Token*> &tokens);
    MultiplicativeExpressionNode* parseMultiExpression(vector<Token*> &tokens);
    UnaryExpressionNode* parseUnaryExpression(vector<Token*> &tokens);
    PrimaryNode* parsePrimary(vector<Token*> &tokens);
    PrimaryType matchPrimaryType(vector<Token*> &tokens);
    ASTNode* tokenToAST(vector<Token*> tokens);

    static void generateCplusCode(string path);
};