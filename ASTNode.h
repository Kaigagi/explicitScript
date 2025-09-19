#pragma once

#include <iostream>
#include <vector>
#include "Tokenizer.h"
using namespace std;

enum class NodeType {
    PROGRAM,
    STATEMENT,
    DECLARATION,
    EXPRESSION,
    OREXPRESSION,
    ANDEXPRESSION,
    EQUALEXPRESSION,
    RELATIONALEXPRESSION,
    ADDITIVEEXPRESSION,
    MULTIPLICATIVEEXPRESSION,
    UNARYEXPRESSION,
    PRIMARYEXPRESSION
};

enum class PrimaryType{
    NUMB,
    STRING,
    UNKNOWN
};

//Used to build an AST (Abstract Syntax Tree)
class ASTNode
{
private:
    NodeType type;
    vector<ASTNode*> children;
public:
    ASTNode(NodeType type);
    virtual ~ASTNode();
    void addChild(ASTNode* node);
    int GetChlldCount();
    string printTree(int depth = 0);
    string nodeTypeToString();
    virtual string printCPlusCode();
    vector<ASTNode*> getChildren();
};

class ExpressionNode : public ASTNode
{
private:

public:
    vector<TokenType> signOrder;
    ExpressionNode();
    ExpressionNode(NodeType type);
    ~ExpressionNode() override;
    string printCPlusCode() override;
    string printMultipleTermExpression(string sign);
    string printMultiTermWithSignOrder();
};

//Its children are the terms in an or expression
class OrExpressionNode : public ExpressionNode
{
private:

public:
    OrExpressionNode();
    ~OrExpressionNode() override;
    string printCPlusCode() override;
};

//Its children are the terms in an and expression
class AndExpressionNode : public ExpressionNode
{
private:

public:
    AndExpressionNode();
    ~AndExpressionNode() override;
    string printCPlusCode() override;
};

class EqualityExpressionNode : public ExpressionNode
{
private:

public:
    EqualityExpressionNode();
    ~EqualityExpressionNode() override;
    string printCPlusCode() override;
};

class RelationalExpressionNode : public ExpressionNode
{
private:

public:
    RelationalExpressionNode();
    ~RelationalExpressionNode() override;
    string printCPlusCode() override;
};

class AdditiveExpressionNode : public ExpressionNode
{
private:

public:
    AdditiveExpressionNode();
    ~AdditiveExpressionNode() override;
    string printCPlusCode() override;
};

class MultiplicativeExpressionNode : public ExpressionNode
{
private:

public:
    MultiplicativeExpressionNode();
    ~MultiplicativeExpressionNode() override;
    string printCPlusCode() override;
};

class UnaryExpressionNode : public ExpressionNode
{
private:
    TokenType unarySign;
public:
    UnaryExpressionNode();
    UnaryExpressionNode(TokenType unarySign);
    ~UnaryExpressionNode() override;
    string printCPlusCode() override;
};

class PrimaryNode : public ExpressionNode
{
private:

public:
    string value;
    PrimaryNode(string value);
    ~PrimaryNode() override;
    string printCPlusCode() override;
};

//------------------------------------------------------
//Statement node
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







