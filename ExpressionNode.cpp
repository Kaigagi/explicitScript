#include "ExpressionNode.h"

// Expression Node -------------------------------------------------
ExpressionNode::ExpressionNode() : ASTNode(NodeType::EXPRESSION) {}
ExpressionNode::ExpressionNode(NodeType type) : ASTNode(type) {}
ExpressionNode::~ExpressionNode() {}
string ExpressionNode::printCPlusCode() {
    vector<ASTNode*> children = getChildren();
    if (children.size() != 1)
    {
        return "";
    }
    return children[0]->printCPlusCode();
}

string ExpressionNode::printMultipleTermExpression(string sign){
    string result = "";
    vector<ASTNode*> children = getChildren();
    for (size_t i = 0; i < children.size(); i++)
    {
        if (i>0)
        {
            result += (" " + sign + " ");
        }
        result += children[i]->printCPlusCode();
    }
    return result;
}

string ExpressionNode::printMultiTermWithSignOrder(){
    string result = "";
    vector<ASTNode*> children = getChildren();
    for (size_t i = 0; i < children.size(); i++)
    {
        if (i>0)
        {
            if (signOrder.size() != children.size() - 1)
            {
                return "";
            }
            
            Token* temp = new Token(signOrder[i-1]);
            result += (" " + temp->tokenTypeToLexeme() + " ");
        }
        result += children[i]->printCPlusCode();
    }
    return result;
}

// OrExpression Node -----------------------------------------------
OrExpressionNode::OrExpressionNode() : ExpressionNode(NodeType::OREXPRESSION) {}
OrExpressionNode::~OrExpressionNode() {}
string OrExpressionNode::printCPlusCode() {
    return printMultipleTermExpression("||");
}

// AndExpression Node ----------------------------------------------
AndExpressionNode::AndExpressionNode() : ExpressionNode(NodeType::ANDEXPRESSION) {}
AndExpressionNode::~AndExpressionNode() {}
string AndExpressionNode::printCPlusCode() {
    return printMultipleTermExpression("&&");
}

// EqualityExpression Node -----------------------------------------
EqualityExpressionNode::EqualityExpressionNode() : ExpressionNode(NodeType::EQUALEXPRESSION) {}
EqualityExpressionNode::~EqualityExpressionNode() {}
string EqualityExpressionNode::printCPlusCode() {
    return printMultiTermWithSignOrder();
}

// RelationalExpression Node ---------------------------------------
RelationalExpressionNode::RelationalExpressionNode() : ExpressionNode(NodeType::RELATIONALEXPRESSION) {}
RelationalExpressionNode::~RelationalExpressionNode() {}
string RelationalExpressionNode::printCPlusCode() {
    return printMultiTermWithSignOrder();
}

// AdditiveExpression Node -----------------------------------------
AdditiveExpressionNode::AdditiveExpressionNode() : ExpressionNode(NodeType::ADDITIVEEXPRESSION) {}
AdditiveExpressionNode::~AdditiveExpressionNode() {}
string AdditiveExpressionNode::printCPlusCode() {
    return printMultiTermWithSignOrder();
}

// MultiplicativeExpression Node -----------------------------------
MultiplicativeExpressionNode::MultiplicativeExpressionNode() : ExpressionNode(NodeType::MULTIPLICATIVEEXPRESSION) {}
MultiplicativeExpressionNode::~MultiplicativeExpressionNode() {}
string MultiplicativeExpressionNode::printCPlusCode() {
    return printMultiTermWithSignOrder();
}

// UnaryExpression Node --------------------------------------------
UnaryExpressionNode::UnaryExpressionNode(TokenType unarySign) 
    : ExpressionNode(NodeType::UNARYEXPRESSION), unarySign(unarySign) {}

UnaryExpressionNode::UnaryExpressionNode() 
    : ExpressionNode(NodeType::UNARYEXPRESSION) {}

UnaryExpressionNode::~UnaryExpressionNode() {}

string UnaryExpressionNode::printCPlusCode() {
    string result = "";
    switch (this->unarySign)
    {
    case TokenType::MINUS:{
        result += "-";
        break;
    }
    case TokenType::EXCLAMATION:{
        result += "!";
        break;
    }
    default:
        break;
    }
    for (ASTNode* child : getChildren()) {
        result += child->printCPlusCode();
    }
    return result;
}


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