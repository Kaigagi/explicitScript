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
    this->children.push_back(node);
}

vector<ASTNode*> ASTNode::getChildren(){
    return children;
}

string ASTNode::nodeTypeToString() {
    switch (this->type) {
        case NodeType::PROGRAM:     return "PROGRAM";
        case NodeType::STATEMENT:   return "STATEMENT";
        case NodeType::DECLARATION: return "DECLARATION";
        default:                    return "UNKNOWN";
    }
}

// Recursive print function
string ASTNode::printTree(int depth)
{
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

// Declaration Node ------------------------------------------------
DeclarationNode::~DeclarationNode() {
    // cleanup if needed
}

DeclarationNode::DeclarationNode(string identifier, PrimaryType type, string value) : ASTNode(NodeType::DECLARATION)
{
    this->identifier = identifier;
    this->type = type;
    this->value = value;
}

string DeclarationNode::printCPlusCode(){
    switch (type)
    {
    case PrimaryType::NUMB :
        {
            return "int " + identifier + " = " + value + ";";
        }
    
    default:
        break;
    }
}