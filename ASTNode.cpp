#include "ASTNode.h"
#include <sstream>
#include "Tokenizer.h"
#include "ExpressionNode.h"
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
        case NodeType::PROGRAM:                  return "PROGRAM";
        case NodeType::STATEMENT:                return "STATEMENT";
        case NodeType::DECLARATION:              return "DECLARATION";
        case NodeType::ASSIGNMENT:               return "ASSIGNMENT";
        case NodeType::IF:                       return "IF";
        case NodeType::PRINT:                    return "PRINT";
        case NodeType::EXPRESSION:               return "EXPRESSION";
        case NodeType::OREXPRESSION:             return "OREXPRESSION";
        case NodeType::ANDEXPRESSION:            return "ANDEXPRESSION";
        case NodeType::EQUALEXPRESSION:          return "EQUALEXPRESSION";
        case NodeType::RELATIONALEXPRESSION:     return "RELATIONALEXPRESSION";
        case NodeType::ADDITIVEEXPRESSION:       return "ADDITIVEEXPRESSION";
        case NodeType::MULTIPLICATIVEEXPRESSION: return "MULTIPLICATIVEEXPRESSION";
        case NodeType::UNARYEXPRESSION:          return "UNARYEXPRESSION";
        case NodeType::PRIMARYEXPRESSION:        return "PRIMARYEXPRESSION";
        default:                                 return "UNKNOWN";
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

