#pragma once

#include <iostream>
#include <vector>
using namespace std;

enum class NodeType{
    PROGRAM,
    STATEMENT,
    DECLARATION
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
};





