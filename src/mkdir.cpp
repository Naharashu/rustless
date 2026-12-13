#include <exception>
#include <filesystem>
#include <iostream>
#include <vector>
#include <sys/stat.h>


int main(int argc, char* argv[]) {
    std::vector<std::string> dirs;
    bool check_if_exist = false;
    bool has_mode = false;
    mode_t mode = 0777;
    for(int i=1;i<argc;i++) {
        std::string arg_ = argv[i];
        if(arg_.starts_with('-')) {
            const std::string arg = arg_.substr(1);
            for(size_t j = 0; j < arg.size(); j++) {
                char x = arg[j];
                if(x=='p') check_if_exist = true;
                else if(x=='m') {
                    std::string mode_str;
                    if(j + 1 < arg.size()) {
                        mode_str = arg.substr(j + 1);
                    } else if(i + 1 < argc) {
                        mode_str = argv[++i];
                    } else {
                        std::cerr << "mkdir: option requires an argument -- 'm'\n";
                        return 1;
                    }
                    try {
                        size_t pos = 0;
                        unsigned long val = std::stoul(mode_str, &pos, 8);
                        if(pos != mode_str.size() || val > 07777) {
                            std::cerr << "mkdir: invalid mode '" << mode_str << "'\n";
                            return 1;
                        }
                        mode = static_cast<mode_t>(val);
                        has_mode = true;
                    } catch(...) {
                        std::cerr << "mkdir: invalid mode '" << mode_str << "'\n";
                        return 1;
                    }
                    break;
                }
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
        if(std::filesystem::exists(p)&&!check_if_exist) {
            std::cerr << "Directory '" << p << "' already exists\n";
            exit_c = 1;
            continue;
        }
        try {
            bool created = check_if_exist
                ? std::filesystem::create_directories(p)
                : std::filesystem::create_directory(p);
            if(created && has_mode) {
                if(chmod(p.c_str(), mode) == -1) {
                    perror("chmod");
                    return 1;
                }
            }
        } catch(std::exception& e) {
            std::cerr << e.what() << '\n';
            exit_c = 1;
        }
    }
    return exit_c;
}