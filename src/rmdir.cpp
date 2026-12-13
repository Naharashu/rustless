#include <cstdio>
#include <exception>
#include <filesystem>
#include <iostream>
#include <vector>
#include <sys/stat.h>
#include <unistd.h>


int main(int argc, char* argv[]) {
    std::vector<std::string> dirs;
    bool rem = false;
    for(int i=1;i<argc;i++) {
        std::string arg_ = argv[i];
        if(arg_.starts_with('-')) {
            const std::string arg = arg_.substr(1);
            for(size_t j = 0; j < arg.size(); j++) {
                char x = arg[j];
                if(x=='p') rem = true;
            }
        }
        else {
            dirs.push_back(arg_);
        }
    }

    if(dirs.empty()) {
        std::cerr << "Usage: mkdir [OPTIONS] dirname\n";
        return 1;
    }

    int exit_c = 0;
    for(auto& x : dirs) {
        std::filesystem::path p = std::filesystem::path(x).lexically_normal();
        if (p.filename().empty() && p.has_parent_path()) {
            p = p.parent_path();
        }

        if (rmdir(p.c_str()) == -1) {
            perror(("rmdir: " + p.string()).c_str());
            exit_c = 1;
            continue;
        }

        if (rem) {
            while (p.has_parent_path()) {
                p = p.parent_path();
                if (p.empty() || p == "." || p == "/") break;
                if (rmdir(p.c_str()) == -1) {
                    perror(("rmdir: " + p.string()).c_str());
                    exit_c = 1;
                    break;
                }
            }
        }
    }
    return exit_c;
}