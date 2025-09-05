#include <iostream>
#include <sstream>
#include <string>
<<<<<<< HEAD
#include <fstream>
#include "./Tokenizer.h"
#include "./Parser.h"

using namespace std;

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
    
=======
#include "./Tokenizer.h"

using namespace std;

int main() {
    std::string text = "declare x  = 5 as number";
    Tokenizer* tokenizer = new Tokenizer();
    tokenizer->tokenize(text);
>>>>>>> f5041f5fef41b5d3be57a8f1a4f62194f611420d
}