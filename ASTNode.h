#pragma once

#include <iostream>
#include <vector>
#include "Tokenizer.h"
using namespace std;

enum class NodeType {
    PROGRAM,
    STATEMENT,
    DECLARATION,
    ASSIGNMENT,
    IF,
    PRINT,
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











