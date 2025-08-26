#include <iostream>
#include <sstream>
#include <string>
#include "./Tokenizer.h"

using namespace std;

int main() {
    std::string text = "declare x  = 5 as number";
    Tokenizer* tokenizer = new Tokenizer();
    tokenizer->tokenize(text);
}