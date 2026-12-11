#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <ios>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    uint64_t max_l = 10;
    std::string input;
    bool weird_dashes = false;
    std::vector<std::string> files;
    for(int i=1;i<argc;i++) {
        std::string arg = argv[i];
        if(!weird_dashes && arg=="-n") {
            char* endptr;
            if(i+1>=argc) max_l = 10;
            else max_l = strtoull(argv[++i], &endptr, 10);
        } else if(!weird_dashes&&arg.starts_with("-n")) {
            std::string n = arg.substr(2);
            std::istringstream s(n);
            uint64_t val;
            if(!n.empty() && n[0] != '-' && !std::isspace(static_cast<unsigned char>(n[0])) && (s >> val) && s.eof()) {
                max_l = val;
            }
            else {
                std::cerr << "Usage: -nNumber or -n Number of lines\n";
                return 1;
            }
        }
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

    auto head = [&](std::istream& in) {
        uint64_t lines = 0;
        char buffer[4096];
        if(max_l == 0) return;
        while(in.read(buffer, sizeof(buffer)) || in.gcount() > 0) {
            std::streamsize n = in.gcount();
            for(std::streamsize i=0;i<n;i++) {
                if(buffer[i]=='\n' && ++lines >= max_l) {
                    std::cout.write(buffer, i+1);
                    return;
                }
            }
            std::cout.write(buffer, n);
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
            head(f);
        } else {
            head(std::cin);
        }
    }
    return exit_c;
}