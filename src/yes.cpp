#include <iostream>

int main(int argc, char* argv[]) {
    std::string key = "";

    for(int i=1;i<argc;i++) {
        key += argv[i];
    }

    if(key.empty()) key = 'y';
    while(true) {
        std::cout << key << '\n';
    }
    return 0;
}