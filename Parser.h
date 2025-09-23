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

    //This is called on every token to see if they match a specific token each rule require
    bool match(vector<Token*> &tokens, TokenType type, string* value = nullptr);

    //There are all the grammar rules parser, each function associate with one grammar rule
    StatementNode* parseStatement(vector<Token*> &tokens);
    DeclarationNode* parseDeclaration(vector<Token*> &tokens);
    IfNode* parseIf(vector<Token*> &tokens);
    AssignmentNode* parseAssignment(vector<Token*> &tokens);
    PrintNode* parsePrint(vector<Token*> &tokens);

    //These are the nodes which construct the expression
    //All of them are stacked on the AST at once because of the right recursive grammar rule style
    //For example, OrExpressionNode has AndExpressionNode as child and AndExpressionNode will always has EqualityExpressionNode as child
    //The main difference is how many children does one node have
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

    //Turn tokens into AST tree, return the head node
    ASTNode* tokenToAST(vector<Token*> tokens);

    //The entry point of the parser, which get the .exp file at specified path and generate .cpp file from them 
    static void generateCplusCode(string path);
};