#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include "./Tokenizer.h"
#include "./Parser.h"

using namespace std;

string readCodeFile(string path){
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + path);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();  // read entire file into stringstream
    return buffer.str();
}

int main() {
    std::string text = readCodeFile("./example.exp");
    Tokenizer* tokenizer = new Tokenizer();
    Parser* parser = new Parser();

    vector<Token *> tokens = tokenizer->tokenize(text);
    // ASTNode* head = parser->tokenToAST(tokens);
    // cout<<endl;
    // cout<<head->printTree();
    // for (ASTNode* child: head->getChildren())
    // {
    //     cout<<child->printCPlusCode();
    // }
    
}