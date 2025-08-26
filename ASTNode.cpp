#include "ASTNode.h"

ASTNode::ASTNode(NodeType type)
{
}

ASTNode::~ASTNode()
{

}

void ASTNode::addChild(ASTNode* node){
    this->children.push_back(node);
}