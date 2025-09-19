#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include "./Tokenizer.h"
#include "./Parser.h"

using namespace std;

int main() {
    Parser::generateCplusCode("./example.exp");
    return 0;
}