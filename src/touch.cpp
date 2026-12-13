#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    std::vector<std::string> files;
    std::error_code ec;
    for(int i=1;i<argc;i++) {
        const std::string arg = argv[i];
        files.push_back(arg);
    }
    int exit_c = 0;
    for(auto& x : files) {
        std::filesystem::path p(x);
        std::ofstream f(x, std::ios::app);
        if(!f.is_open()) {
            std::cerr << "Cannot create file: " << x << '\n';
            exit_c = 1;
        }
        std::filesystem::last_write_time(x, std::filesystem::file_time_type::clock::now(), ec);
        if (ec) {
            std::cerr << "touch: cannot touch '" << p.string() << "': " << ec.message() << '\n';
            exit_c = 1;
        }
        f.close();
    }
    return exit_c;
}