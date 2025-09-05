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
    ~ASTNode();
    void addChild(ASTNode* node);
    string printTree(int depth = 0);
    string nodeTypeToString();
};

class DeclarationNode : public ASTNode
{
private:
    string identifier;
    PrimaryType type;
    string value;
public:
    DeclarationNode(string identifier, PrimaryType type, string value);
    ~DeclarationNode();
};






