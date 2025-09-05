#include <iostream>
#include <sstream>
#include <string>
#include "./Tokenizer.h"
#include "./Parser.h"

using namespace std;

int main() {
    std::string text = "declare x  = 5 as number";
    Tokenizer* tokenizer = new Tokenizer();
    Parser* parser = new Parser();

    vector<Token *> tokens = tokenizer->tokenize(text);
    ASTNode* head = parser->tokenToAST(tokens);
    cout<<endl;
    cout<<head->printTree();
    for (ASTNode* child: head->getChildren())
    {
        cout<<child->printCPlusCode();
    }
    
}