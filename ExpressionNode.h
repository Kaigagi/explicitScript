#pragma once

#include "Tokenizer.h"
#include "ASTNode.h"

//base class for expression nodes
//Each expression node has a printCPlusCode() function, which return a string represent their C++ code
// printCPlusCode will be called recursively from the head of the AST Tree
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

//Its children are the terms in an equality expression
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