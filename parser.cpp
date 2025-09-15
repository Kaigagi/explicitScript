#include "Parser.h"
#include "Tokenizer.h"

Parser::Parser(/* args */)
{
}

Parser::~Parser()
{
}

bool Parser::match(vector<Token *> &tokens, TokenType type, string *value)
{
    if (tokens[0]->getType() == type)
    {
        if (tokens[0]->getValue() != "")
        {
            *value = tokens[0]->getValue();
        }

        tokens.erase(tokens.begin());
        return true;
    }
    return false;
}

ExpressionNode *Parser::parseExpression(vector<Token*> &tokens){
    return parseOrExpression(tokens);
}

OrExpressionNode *Parser::parseOrExpression(vector<Token*> &tokens){
    OrExpressionNode* orExpr = new OrExpressionNode();
    orExpr->addChild(parseAndExpression(tokens));
    while (true)
    {
        if (match(tokens, TokenType::OR))
        {
            orExpr->addChild(parseAndExpression(tokens));
        } else {
            break;
        }
    }
    return orExpr;
}

AndExpressionNode *Parser::parseAndExpression(vector<Token*> &tokens){
    AndExpressionNode* andExpr = new AndExpressionNode();
    andExpr->addChild(parseEqualExpression(tokens));
    while (true)
    {
        if (match(tokens, TokenType::AND))
        {
            andExpr->addChild(parseEqualExpression(tokens));
        } else {
            break;
        }
    }
    return andExpr;
}

EqualityExpressionNode *Parser::parseEqualExpression(vector<Token*> &tokens){
    EqualityExpressionNode* eqExpr = new EqualityExpressionNode();
    eqExpr->addChild(parseRelationalExpression(tokens));
    while (true)
    {
        if (match(tokens, TokenType::EQUAL) || match(tokens, TokenType::NOEQUAL))
        {
            eqExpr->addChild(parseRelationalExpression(tokens));
        } else {
            break;
        }
    }
    return eqExpr;
}

RelationalExpressionNode *Parser::parseRelationalExpression(vector<Token*> &tokens){
    RelationalExpressionNode* relatExpr = new RelationalExpressionNode();
    relatExpr->addChild(parseAdditiveExpression(tokens));
    while (true)
    {
        if (match(tokens, TokenType::LESS) || match(tokens, TokenType::GREATER)
            || match(tokens, TokenType::EQLESS) || match(tokens, TokenType::EQGREATER))
        {
            relatExpr->addChild(parseAdditiveExpression(tokens));
        } else {
            break;
        }
    }
    return relatExpr;
}

AdditiveExpressionNode *Parser::parseAdditiveExpression(vector<Token*> &tokens){

}

MultiplicativeExpressionNode *Parser::parseMultiExpression(vector<Token*> &tokens){

}

UnaryExpressionNode *Parser::parseUnaryExpression(vector<Token*> &tokens){

}

DeclarationNode *Parser::parseDeclaration(vector<Token *> &tokens)
{
    string identifier;
    string value;
    PrimaryType type;

    if (!match(tokens, TokenType::DECLARE))
        return nullptr;
    if (!match(tokens, TokenType::IDENTIFIER, &identifier))
        return nullptr;
    if (!match(tokens, TokenType::EQUAL))
        return nullptr;
    // TODO: Not only number
    if (!match(tokens, TokenType::NUMBER, &value))
        return nullptr;
    if (!match(tokens, TokenType::AS))
        return nullptr;
    if (!match(tokens, TokenType::TNUMBER))
        return nullptr;

        //return number as default for testing
    return new DeclarationNode(identifier, PrimaryType::NUMB, value);
}

ASTNode *Parser::parseStatement(vector<Token *> &tokens)
{
    switch (tokens[0]->getType())
    {
    case TokenType::DECLARE:
    {
        ASTNode *node = parseDeclaration(tokens);
        return node;
        break;
    }

    default:
        break;
    }
}

ASTNode *Parser::tokenToAST(vector<Token *> tokens)
{
    // start node
    ASTNode *programNode = new ASTNode(NodeType::PROGRAM);
    while (tokens.size() > 0)
    {
        programNode->addChild(parseStatement(tokens));
    }

    return programNode;
}