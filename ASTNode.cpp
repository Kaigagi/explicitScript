#include "ASTNode.h"
#include <sstream>
using namespace std;

ASTNode::ASTNode(NodeType type)
{
<<<<<<< HEAD
    this->type = type;
=======
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
}

ASTNode::~ASTNode()
{
}

void ASTNode::addChild(ASTNode *node)
{
    this->children.push_back(node);
}

<<<<<<< HEAD
vector<ASTNode*> ASTNode::getChildren(){
    return children;
}

=======
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
string ASTNode::nodeTypeToString() {
    switch (this->type) {
        case NodeType::PROGRAM:     return "PROGRAM";
        case NodeType::STATEMENT:   return "STATEMENT";
        case NodeType::DECLARATION: return "DECLARATION";
        default:                    return "UNKNOWN";
    }
}

// Recursive print function
<<<<<<< HEAD
string ASTNode::printTree(int depth)
=======
string ASTNode::printTree(int depth = 0)
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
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

<<<<<<< HEAD
string ASTNode::printCPlusCode(){
    return "";
}

// Declaration Node ------------------------------------------------
DeclarationNode::~DeclarationNode() {
    // cleanup if needed
}

=======
// Declaration Node ------------------------------------------------
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
DeclarationNode::DeclarationNode(string identifier, PrimaryType type, string value) : ASTNode(NodeType::DECLARATION)
{
    this->identifier = identifier;
    this->type = type;
    this->value = value;
<<<<<<< HEAD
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
=======
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
}