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
IfNode::~IfNode() {
    // cleanup if needed
}

IfNode::IfNode(ExpressionNode* condition) : StatementNode(NodeType::IF)
{
    this->condition = condition;
}

string IfNode::printCPlusCode(){
    string result = "";
    result += "if( "+ condition->printCPlusCode() +" ){\n";
    for(ASTNode* child: getChildren()){
        result += child->printCPlusCode();
    }
    result += "}\n";
    return result;
}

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
        return "";
    }
}

// Assignment Statement Node ---------------------------------------------
AssignmentNode::~AssignmentNode() {
    // cleanup if needed
}

AssignmentNode::AssignmentNode(string identifier, ExpressionNode* expr) : StatementNode(NodeType::ASSIGNMENT)
{
    this->identifier = identifier;
    this->expr = expr;

    this->addChild(expr);
}

string AssignmentNode::printCPlusCode(){
    return identifier + " = " + expr->printCPlusCode() + ";\n";
}

// Print Statement Node --------------------------------------------------
PrintNode::~PrintNode() {
    // cleanup if needed
}

PrintNode::PrintNode(string msg) : StatementNode(NodeType::PRINT)
{
    this->msg = msg;
}

string PrintNode::printCPlusCode(){
    return "cout<< "+this->msg +";\n";
}
