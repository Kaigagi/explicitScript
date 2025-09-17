#include "ASTNode.h"
#include <sstream>
using namespace std;

ASTNode::ASTNode(NodeType type)
{
    this->type = type;
}

ASTNode::~ASTNode()
{
}

void ASTNode::addChild(ASTNode *node)
{
    if (node == nullptr)
    {
        return;
    }
    
    this->children.push_back(node);
}

int ASTNode::GetChlldCount()
{
    return this->children.size();
}

vector<ASTNode*> ASTNode::getChildren(){
    return children;
}

string ASTNode::nodeTypeToString() {
    switch (this->type) {
        case NodeType::PROGRAM:     return "PROGRAM";
        case NodeType::STATEMENT:   return "STATEMENT";
        case NodeType::DECLARATION: return "DECLARATION";
        case NodeType::EXPRESSION:  return "EXPRESSION";
        default:                    return "UNKNOWN";
    }
}

// Recursive print function
string ASTNode::printTree(int depth)
{
    cout<<endl<<"Printing AST Tree:"<<endl;
    std::ostringstream oss;

    // Indentation based on depth
    for (int i = 0; i < depth; i++)
        oss << "  ";

    // Print current node
    oss << (nodeTypeToString()) << "\n";

    // Recursively print children
    for (ASTNode *child : children)
    {
        oss << child->printTree(depth + 1);
    }

    return oss.str();
}

string ASTNode::printCPlusCode(){
    return "";
}

// Statement Node ------------------------------------------------
StatementNode::StatementNode(NodeType type): ASTNode(type){

}

StatementNode::~StatementNode(){

}

string StatementNode::printCPlusCode(){
    return "";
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
    return this->expr->printCPlusCode();
}

// Expression Node -------------------------------------------------
ExpressionNode::ExpressionNode() : ASTNode(NodeType::EXPRESSION) {}
ExpressionNode::ExpressionNode(NodeType type) : ASTNode(type) {}
ExpressionNode::~ExpressionNode() {}
string ExpressionNode::printCPlusCode() { return ""; }

// OrExpression Node -----------------------------------------------
OrExpressionNode::OrExpressionNode() : ExpressionNode() {}
OrExpressionNode::~OrExpressionNode() {}
string OrExpressionNode::printCPlusCode() { return ""; }

// AndExpression Node ----------------------------------------------
AndExpressionNode::AndExpressionNode() : ExpressionNode() {}
AndExpressionNode::~AndExpressionNode() {}
string AndExpressionNode::printCPlusCode() { return ""; }

// EqualityExpression Node -----------------------------------------
EqualityExpressionNode::EqualityExpressionNode() : ExpressionNode() {}
EqualityExpressionNode::~EqualityExpressionNode() {}
string EqualityExpressionNode::printCPlusCode() { return ""; }

// RelationalExpression Node ---------------------------------------
RelationalExpressionNode::RelationalExpressionNode() : ExpressionNode() {}
RelationalExpressionNode::~RelationalExpressionNode() {}
string RelationalExpressionNode::printCPlusCode() { return ""; }

// AdditiveExpression Node -----------------------------------------
AdditiveExpressionNode::AdditiveExpressionNode() : ExpressionNode() {}
AdditiveExpressionNode::~AdditiveExpressionNode() {}
string AdditiveExpressionNode::printCPlusCode() { return ""; }

// MultiplicativeExpression Node -----------------------------------
MultiplicativeExpressionNode::MultiplicativeExpressionNode() : ExpressionNode() {}
MultiplicativeExpressionNode::~MultiplicativeExpressionNode() {}
string MultiplicativeExpressionNode::printCPlusCode() { return ""; }

// UnaryExpression Node --------------------------------------------
UnaryExpressionNode::UnaryExpressionNode() : ExpressionNode() {}
UnaryExpressionNode::~UnaryExpressionNode() {}
string UnaryExpressionNode::printCPlusCode() { return ""; }


// Primary Node -----------------------------------------------------
PrimaryNode::~PrimaryNode() {
    // cleanup if needed
}

PrimaryNode::PrimaryNode(string value) : ExpressionNode()
{
    this->value = value;
}

string PrimaryNode::printCPlusCode(){
    return this->value;
}