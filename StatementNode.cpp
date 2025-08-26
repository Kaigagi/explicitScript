#include <iostream>
#include <vector>
#include "ExpressionNode.h"
using namespace std;

class StatementNode
{
private:
    /* data */
public:
    StatementNode(/* args */);
    ~StatementNode();
};

StatementNode::StatementNode(/* args */)
{
}

StatementNode::~StatementNode()
{
}

class DeclarationNode : public StatementNode
{
private:
    string identifier;
    ExpressionNode expr;
public:
    DeclarationNode(/* args */);
    ~DeclarationNode();
};

DeclarationNode::DeclarationNode(/* args */)
{

}

DeclarationNode::~DeclarationNode()
{
}

