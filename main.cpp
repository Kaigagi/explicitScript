#include <iostream>
#include <sstream>
#include <string>
#include <fstream>
#include <filesystem>
#include "./Tokenizer.h"
#include "./Parser.h"

using namespace std;
namespace fs = std::filesystem;

int main() {
    string testFolder = "./testcases";

    try {
        for (const auto& entry : fs::directory_iterator(testFolder)) {
            if (entry.is_regular_file() && entry.path().extension() == ".exp") {
                cout << "Processing: " << entry.path() << endl;
                Parser::generateCplusCode(entry.path().string());
            }
        }
    } catch (const fs::filesystem_error& e) {
        cerr << "Filesystem error: " << e.what() << endl;
        return 1;
    }

    return 0;
}