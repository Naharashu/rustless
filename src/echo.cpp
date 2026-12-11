#include <iostream>

int main(int argc, char* argv[]) {
    bool new_line = true;
    std::string text;
    for(int i=1;i<argc;i++) {
        std::string arg = argv[i];
        if(arg=="-n"&&i==1) new_line = false;
        else {
            text += ' ' + arg;
        }
    }
    std::cout << text.substr(1);
    if(new_line) std::cout << '\n';
    return 0;
}