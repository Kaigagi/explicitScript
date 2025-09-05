#pragma once

#include <iostream>
#include <vector>
using namespace std;

enum class NodeType{
    PROGRAM,
    STATEMENT,
    DECLARATION
};

enum class PrimaryType{
    NUMB,
    STRING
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
    string printTree(int depth = 0);
    string nodeTypeToString();
    virtual string printCPlusCode();
    vector<ASTNode*> getChildren();
};

class DeclarationNode : public ASTNode
{
private:
    string identifier;
    PrimaryType type;
    string value;
public:
    DeclarationNode(string identifier, PrimaryType type, string value);
    ~DeclarationNode() override;
    string printCPlusCode() override;
};

class ExpressionNode : public ASTNode
{
private:
    string identifier;
    PrimaryType type;
    string value;
public:
    ExpressionNode(string identifier, PrimaryType type, string value);
    ~ExpressionNode() override;
    string printCPlusCode() override;
};






