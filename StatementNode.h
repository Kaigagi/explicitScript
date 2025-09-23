#pragma once

#include "ASTNode.h"
#include "ExpressionNode.h"

//------------------------------------------------------
//Statement node
//The statement node - the same as expression node but for the statement
//Also have printCPlusCode
class StatementNode : public ASTNode
{
private:

public:
    StatementNode(NodeType type);
    ~StatementNode() override;
    string printCPlusCode() override;
};

class DeclarationNode : public StatementNode
{
private:
    string identifier;
    ExpressionNode* expr;
    PrimaryType type;
public:
    DeclarationNode(string identifier, ExpressionNode* expr, PrimaryType type);
    ~DeclarationNode() override;
    string printCPlusCode() override;
};

class IfNode : public StatementNode
{
private:
    ExpressionNode* condition;
public:
    IfNode(ExpressionNode* condition);
    ~IfNode() override;
    string printCPlusCode() override;
};

class AssignmentNode : public StatementNode
{
private:
    string identifier;
    ExpressionNode* expr;
public:
    AssignmentNode(string identifier, ExpressionNode* expr);
    ~AssignmentNode() override;
    string printCPlusCode() override;
};

class PrintNode : public StatementNode
{
private:
    string msg;
public:
    PrintNode(string msg);
    ~PrintNode() override;
    string printCPlusCode() override;
};