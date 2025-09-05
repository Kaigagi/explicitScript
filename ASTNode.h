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
<<<<<<< HEAD
    virtual ~ASTNode();
    void addChild(ASTNode* node);
    string printTree(int depth = 0);
    string nodeTypeToString();
    virtual string printCPlusCode();
    vector<ASTNode*> getChildren();
=======
    ~ASTNode();
    void addChild(ASTNode* node);
    string printTree(int depth);
    string nodeTypeToString();
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
};

class DeclarationNode : public ASTNode
{
private:
    string identifier;
    PrimaryType type;
    string value;
public:
    DeclarationNode(string identifier, PrimaryType type, string value);
<<<<<<< HEAD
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
=======
    ~DeclarationNode();
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
};






