#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

enum styles {
    ALL_LINES,
    NON_EMPTY,
    NONE,
};


styles st = ALL_LINES;  

int main(int argc, char* argv[]) {
    std::string input;
    bool weird_dashes = false;
    uint64_t lines = 1;
    uint32_t inc = 1;
    std::vector<std::string> files;
    for(int i=1;i<argc;i++) {
        std::string arg = argv[i];
        if(arg=="--") {
            weird_dashes = !weird_dashes;
            continue;
        } else if(arg=="-b"&&!weird_dashes) {
            if(i+1<argc) {
                std::string style = argv[++i];
                switch (style.at(0)) {
                    case 'a': st = ALL_LINES; break;
                    case 't': st = NON_EMPTY; break;
                    case 'n': st = NONE; break;
                }
            }
        }
        else if(arg=="-v"&&!weird_dashes) {
            char* endptr;
            if(i+1>=argc) break;
            else lines = strtoull(argv[++i], &endptr, 10);
        } 
        else if(arg=="-i"&&!weird_dashes) {
            char* endptr;
            if(i+1>=argc) break;
            else inc = strtoull(argv[++i], &endptr, 10);
        } 
        else {
            if(!std::filesystem::exists(arg)) {
                std::cerr << "Invalid option '" << arg << "'\n";
                return 1;
            }
            files.push_back(arg);
        }
    }

    if (files.empty()) {
        files.push_back("-");
    }
    auto nl = [&](std::istream& in) {
        std::string s;
        while(std::getline(in, s) || in.gcount() > 0) {
            if(st==NON_EMPTY&&s.empty()) continue;
            std::streamsize n = in.gcount();
            if(st==NONE) std::cout << ' ' << s << '\n';
            else std::cout << lines << ' ' << s << '\n';
            lines += inc;
        }
    };

    int exit_c = 0;
    for(const auto& x : files) {
        if(x!="-") {
            std::ifstream f(x, std::ios::binary);
            if(!f.is_open()) {
                std::cerr << "Cannot open file " << x << '\n';
                exit_c = 1;
                continue;
            }
            nl(f);
        } else {
            nl(std::cin);
        }
    }
    return exit_c;
}