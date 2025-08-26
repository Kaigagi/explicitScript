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

//Declaration Node ------------------------------------------------
DeclarationNode::DeclarationNode(string identifier, PrimaryType type, string value){
    this->identifier = identifier;
    this->type = type;
    this->value = value;
}