#include <iostream>
#include <sstream>
#include <string>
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
    std::string inputFile = "./example.exp";
    std::string text = readCodeFile(inputFile);
    Tokenizer* tokenizer = new Tokenizer();
    Parser* parser = new Parser();

    vector<Token *> tokens = tokenizer->tokenize(text);
    ASTNode* head = parser->tokenToAST(tokens);
    cout<<endl;
    cout<<head->printTree();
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
        return 1;
    }

    // Write C++ code generated from AST
    for (ASTNode* child : head->getChildren()) {
        outFile << child->printCPlusCode() << "\n";
    }

    outFile.close();
    return 0;
    
}