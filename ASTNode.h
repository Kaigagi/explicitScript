#pragma once

#include <iostream>
#include <vector>
using namespace std;

enum class NodeType{
    STATEMENT,
    DECLARATION
};

//Used to build an AST (Abstract Syntax Tree)
class ASTNode
{
private:
    NodeType type;
public:
    ASTNode(NodeType type);
    ~ASTNode();
};





