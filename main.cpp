#include <iostream>
#include <sstream>
#include <string>

using namespace std;

int main() {
    std::string text = "declare x = 5 + 3;";
    std::istringstream iss(text);
    std::string word;

    while (iss >> word) {
        std::cout << word << std::endl;
    }
}