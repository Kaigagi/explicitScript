#include "Parser.h"
#include "Tokenizer.h"
#include "ExpressionNode.h"
#include <sstream>
#include <string>
#include <fstream>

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
        if (tokens[0]->getValue() != "" && value != nullptr)
        {
            *value = tokens[0]->getValue();
        }

        tokens.erase(tokens.begin());
        return true;
    }
    return false;
}

ExpressionNode *Parser::parseExpression(vector<Token*> &tokens){
    ExpressionNode* expr = new ExpressionNode();
    OrExpressionNode* orExpr = parseOrExpression(tokens);
    if (orExpr == nullptr)
    {
        return nullptr;
    }
    expr->addChild(orExpr);
    return expr;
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
    if (orExpr->GetChlldCount() == 0)
    {
        return nullptr;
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
    if (andExpr->GetChlldCount() == 0)
    {
        return nullptr;
    }
    return andExpr;
}

EqualityExpressionNode *Parser::parseEqualExpression(vector<Token*> &tokens){
    EqualityExpressionNode* eqExpr = new EqualityExpressionNode();
    eqExpr->addChild(parseRelationalExpression(tokens));
    while (true)
    {
        if (match(tokens, TokenType::DOUBLEEQUAL))
        {
            eqExpr->addChild(parseRelationalExpression(tokens));
            eqExpr->signOrder.push_back(TokenType::DOUBLEEQUAL);
        } else if (match(tokens, TokenType::NOEQUAL)) {
            eqExpr->addChild(parseRelationalExpression(tokens));
            eqExpr->signOrder.push_back(TokenType::NOEQUAL);
        } else {
            break;
        }
    }
    if (eqExpr->GetChlldCount() == 0)
    {
        return nullptr;
    }
    return eqExpr;
}

RelationalExpressionNode *Parser::parseRelationalExpression(vector<Token*> &tokens) {
    RelationalExpressionNode* relatExpr = new RelationalExpressionNode();
    relatExpr->addChild(parseAdditiveExpression(tokens));

    while (true) {
        if (match(tokens, TokenType::LESS)) {
            relatExpr->signOrder.push_back(TokenType::LESS);
            relatExpr->addChild(parseAdditiveExpression(tokens));
        }
        else if (match(tokens, TokenType::GREATER)) {
            relatExpr->signOrder.push_back(TokenType::GREATER);
            relatExpr->addChild(parseAdditiveExpression(tokens));
        }
        else if (match(tokens, TokenType::EQLESS)) {
            relatExpr->signOrder.push_back(TokenType::EQLESS);
            relatExpr->addChild(parseAdditiveExpression(tokens));
        }
        else if (match(tokens, TokenType::EQGREATER)) {
            relatExpr->signOrder.push_back(TokenType::EQGREATER);
            relatExpr->addChild(parseAdditiveExpression(tokens));
        }
        else {
            break;
        }
    }

    if (relatExpr->GetChlldCount() == 0) {
        return nullptr;
    }
    return relatExpr;
}

AdditiveExpressionNode *Parser::parseAdditiveExpression(vector<Token*> &tokens) {
    AdditiveExpressionNode* addExpr = new AdditiveExpressionNode();
    addExpr->addChild(parseMultiExpression(tokens));

    while (true) {
        if (match(tokens, TokenType::PLUS)) {
            addExpr->signOrder.push_back(TokenType::PLUS);
            addExpr->addChild(parseMultiExpression(tokens));
        }
        else if (match(tokens, TokenType::MINUS)) {
            addExpr->signOrder.push_back(TokenType::MINUS);
            addExpr->addChild(parseMultiExpression(tokens));
        }
        else {
            break;
        }
    }

    if (addExpr->GetChlldCount() == 0) {
        return nullptr;
    }
    return addExpr;
}

MultiplicativeExpressionNode *Parser::parseMultiExpression(vector<Token*> &tokens){
    MultiplicativeExpressionNode* multiExpr = new MultiplicativeExpressionNode();
    multiExpr->addChild(parseUnaryExpression(tokens));
    while (true)
    {
        if (match(tokens, TokenType::MULTI))
        {
            multiExpr->signOrder.push_back(TokenType::MULTI);
            multiExpr->addChild(parseUnaryExpression(tokens));
        } else if (match(tokens, TokenType::DIVID)) {
            multiExpr->signOrder.push_back(TokenType::DIVID);
            multiExpr->addChild(parseUnaryExpression(tokens));
        } else {
            break;
        }
    }
    if (multiExpr->GetChlldCount() == 0)
    {
        return nullptr;
    }
    return multiExpr;
}

UnaryExpressionNode *Parser::parseUnaryExpression(vector<Token*> &tokens){
    UnaryExpressionNode* unaExpr = new UnaryExpressionNode();
    if (match(tokens, TokenType::EXCLAMATION) || match(tokens, TokenType::MINUS))
    {
        UnaryExpressionNode* nested = parseUnaryExpression(tokens);
        if (nested == nullptr)
        {
            return nullptr;
        }
        unaExpr->addChild(nested);
    } else{
        unaExpr->addChild(parsePrimary(tokens));
    }

    if (unaExpr->GetChlldCount() == 0)
    {
        return nullptr;
    }
    return unaExpr;
}

PrimaryNode *Parser::parsePrimary(vector<Token*> &tokens){
    string value;
    if (match(tokens, TokenType::NUMBER, &value) || match(tokens, TokenType::STRING, &value) 
    || match(tokens, TokenType::IDENTIFIER, &value))
    {
        return new PrimaryNode(value);
    } else {
        return nullptr;
    }
}

PrimaryType Parser::matchPrimaryType(vector<Token *> &tokens){
    if (match(tokens, TokenType::TNUMBER))
    {
        return PrimaryType::NUMB;
    } else if (match(tokens, TokenType::TSTRING))
    {
        return PrimaryType::STRING;
    } else {
        return PrimaryType::UNKNOWN;
    }
}

DeclarationNode *Parser::parseDeclaration(vector<Token *> &tokens)
{
    string identifier;
    string value;
    PrimaryType type;
    ExpressionNode* expr = new ExpressionNode;

    if (!match(tokens, TokenType::DECLARE))
        return nullptr;
    if (!match(tokens, TokenType::IDENTIFIER, &identifier))
        return nullptr;
    if (!match(tokens, TokenType::EQUAL))
        return nullptr;
    // TODO: Not only number
    expr = parseExpression(tokens);
    if (!match(tokens, TokenType::AS))
        return nullptr;
    type = matchPrimaryType(tokens);
    if (type == PrimaryType::UNKNOWN)
    {
        return nullptr;
    }
    return new DeclarationNode(identifier, expr, type);
}

IfNode* Parser::parseIf(vector<Token*> &tokens){
    ExpressionNode* condition = new ExpressionNode;
    if (!match(tokens, TokenType::IF))
    {
        return nullptr;
    }
    condition = parseExpression(tokens);
    if (!match(tokens, TokenType::DO))
    {
        return nullptr;
    }
    if (!match(tokens, TokenType::LCURBRACE))
    {
        return nullptr;
    }
    if (!match(tokens, TokenType::NEWLINE))
    {
        return nullptr;
    }

    IfNode* ifnode = new IfNode(condition);
    while (tokens.size() > 0)
    {
        StatementNode* statement = parseStatement(tokens);
        if (statement == nullptr)
        {
            break;;
        } else {
            ifnode->addChild(statement);
        }
        //Require new line to start new statement
        if (!match(tokens, TokenType::NEWLINE))
        {
            break;
        }
    }
    if (!match(tokens, TokenType::RCURBRACE))
    {
        return nullptr;
    }
    
    if (ifnode->getChildren().size() < 1)
    {
        return nullptr;
    }
    return ifnode;
}

AssignmentNode* Parser::parseAssignment(vector<Token*> &tokens){
    string identifier;
    string value;
    ExpressionNode* expr = new ExpressionNode;

    if (!match(tokens, TokenType::IDENTIFIER, &identifier))
        return nullptr;
    if (!match(tokens, TokenType::EQUAL))
        return nullptr;
    // TODO: Not only number
    expr = parseExpression(tokens);
    return new AssignmentNode(identifier, expr);
}

PrintNode* Parser::parsePrint(vector<Token*> &tokens){
    string value;
    if (!match(tokens, TokenType::PRINT))
    {
        return nullptr;
    }
    if (!match(tokens, TokenType::STRING, &value))
    {
        return nullptr;
    }
    return new PrintNode(value);
}

StatementNode *Parser::parseStatement(vector<Token *> &tokens)
{
    switch (tokens[0]->getType())
    {
    case TokenType::DECLARE:
    {
        DeclarationNode *node = parseDeclaration(tokens);
        return node;
    }
    case TokenType::IF:
    {
        IfNode *node = parseIf(tokens);
        return node;
    }
    case TokenType::IDENTIFIER:
    {
        AssignmentNode* node = parseAssignment(tokens);
        return node;
    }
    case TokenType::PRINT:
    {
        PrintNode* node = parsePrint(tokens);
        return node;
    }

    default:
        return nullptr;
    }
}

ASTNode *Parser::tokenToAST(vector<Token *> tokens)
{
    // start node
    ASTNode *programNode = new ASTNode(NodeType::PROGRAM);
    while (tokens.size() > 0)
    {
        StatementNode* statement = parseStatement(tokens);
        if (statement == nullptr)
        {
            break;;
        } else {
            programNode->addChild(statement);
        }
        //Require new line to start new statement
        if (!match(tokens, TokenType::NEWLINE))
        {
            break;
        }
        
    }

    return programNode;
}

std::string readCodeFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + path);
    }

    std::string line;
    std::stringstream buffer;

    while (std::getline(file, line)) {
        buffer << line << " \\n "; // insert " \n " between lines to detect new line
    }

    return buffer.str();
}

void Parser::generateCplusCode(string path) {
    std::string inputFile = path;
    std::string text = readCodeFile(inputFile);
    Tokenizer* tokenizer = new Tokenizer();
    Parser* parser = new Parser();

    vector<Token *> tokens = tokenizer->tokenize(text);
    ASTNode* head = parser->tokenToAST(tokens);
    cout << endl;
    cout << head->printTree();

    // Build output filename by replacing extension with .cpp
    std::string outputFile = inputFile;
    size_t pos = outputFile.find_last_of('.');
    if (pos != std::string::npos) {
        outputFile = outputFile.substr(0, pos) + ".cpp";
    } else {
        outputFile += ".cpp"; // fallback if no extension
    }

    // Open file for writing
    ofstream outFile(outputFile);
    if (!outFile.is_open()) {
        cerr << "Error: could not open output file " << outputFile << endl;
        return;
    }

    // Add basic library
    outFile << "#include <iostream>\n";
    outFile << "using namespace std;\n\n";

    //Add template main function
    outFile << "int main() {\n";

    // Write C++ code generated from AST inside main
    for (ASTNode* child : head->getChildren()) {
        outFile << "    " << child->printCPlusCode() << "\n";
    }

    //Close main function
    outFile << "    return 0;\n";
    outFile << "}\n";

    outFile.close();
}