#include "StatementNode.h"

// Statement Node ------------------------------------------------
StatementNode::StatementNode(NodeType type): ASTNode(type){

}

StatementNode::~StatementNode(){

}

string StatementNode::printCPlusCode(){
    return "";
}

// If Statement Node ------------------------------------------------

// Declaration Node ------------------------------------------------
DeclarationNode::~DeclarationNode() {
    // cleanup if needed
}

DeclarationNode::DeclarationNode(string identifier, ExpressionNode* expr, PrimaryType type) : StatementNode(NodeType::DECLARATION)
{
    this->identifier = identifier;
    this->expr = expr;
    this->type = type;

    this->addChild(expr);
}

string DeclarationNode::printCPlusCode(){
    switch (type)
    {
    case PrimaryType::NUMB:
        return "int " + identifier + " = " + expr->printCPlusCode() + ";\n";
        break;
    case PrimaryType::STRING:
        return "string " + identifier + " = " + expr->printCPlusCode() + ";\n";
        break;
    default:
        break;
    }
}

