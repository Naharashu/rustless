#include <cstddef>
#include <fstream>
#include <ios>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    bool unbuf = false;
    std::string input;
    bool weird_dashes = false;
    std::vector<std::string> files;
    for(int i=1;i<argc;i++) {
        std::string arg = argv[i];
        if(!weird_dashes && arg=="-u") unbuf = true;
        else if(arg=="--"&&!weird_dashes) {
            weird_dashes = true;
            continue;
        } else {
            files.push_back(arg);
        }
    }

    if (files.empty()) {
        files.push_back("-");
    }

    int exit_c = 0;
    for(const auto& x : files) {
        if(!unbuf&&x!="-") {
            char buffer[4096];
            std::ifstream f(x);
            if(!f.is_open()) {
                std::cerr << "Cannot open file " << x << '\n';
                exit_c = 1;
                continue;
            }
            while(f.read(buffer, sizeof(buffer)) || f.gcount() > 0)  {
                std::cout.write(buffer, f.gcount());
            }
            f.close();
        }
        else if(x != "-"){
            std::ifstream f(x);
            std::cout << std::unitbuf;
            if(!f.is_open()) {
                std::cerr << "Cannot open file " << x << '\n';
                exit_c = 1;
                continue;
            }
            char c;
            while(f.get(c)) {
                std::cout.put(c);
            }
            f.close();
        }

        else if(!unbuf&&x=="-") {
            char buffer[4096];
            std::istream* f = &std::cin;
            if(f->bad()) {
                std::cerr << "Cannot open file " << x << '\n';
                exit_c = 1;
                continue;
            }
            while(f->read(buffer, sizeof(buffer)) || f->gcount() > 0)  {
                std::cout.write(buffer, f->gcount());
            }
        }
        else {
            std::cout << std::unitbuf;
            std::istream* f = &std::cin;
            if(f->bad()) {
                std::cerr << "Cannot open file " << x << '\n';
                exit_c = 1;
                continue;
            }
            char c;
            while(f->get(c)) {
                std::cout.put(c);
            }
        }
    }
    return exit_c;
}