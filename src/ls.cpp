#include <algorithm>
#include <cstdint>
#include <iostream>
#include <filesystem>
#include <locale>
#include <vector>

bool show_hidden = false;

void print(std::vector<std::string>& v) {
    for(uint64_t i=0;i<v.size();i++) {
        const std::string& path = v[i];
        std::string fname = std::filesystem::path(path).filename().string();
        if(std::filesystem::is_directory(path)) {
            std::cout << "\x1b[0;38;5;75;49m";
        } else if(std::filesystem::is_regular_file(path)) {
            std::cout << "\x1b[0;38;5;11;49m";
        }
        std::cout << fname << ' ';
        if(((i+1)%8)==0) std::cout << '\n';
        std::cout << "\x1b[0m";
    }
}

void sorting(std::vector<std::string>& v, const std::string& s) {
    v.push_back(s);
    std::sort(v.begin(), v.end(), std::locale(""));
}


int main(int argc, char* argv[]) {
    std::string dir = ".";
    for(int i=1;i<argc;i++) {
        std::string arg = argv[i];
        if(arg=="-a") show_hidden = true;
        else {
            dir = arg;
        }
    }
    std::vector<std::string> v;
    for (const auto& entry : std::filesystem::directory_iterator(dir)) {
        if (entry.is_regular_file()) {
            std::string fname = entry.path().string();
            std::string fname_clean = entry.path().filename().string();
            if((fname_clean.at(0)=='.') && !show_hidden) continue;
            else sorting(v, fname);
        } else if (entry.is_directory()) {
            std::string fname = entry.path().string();
            std::string fname_clean = entry.path().filename().string();
            if((fname_clean.at(0)=='.') && !show_hidden) continue;
            else sorting(v, fname);
        }
    }
    print(v);
    std::cout << '\n';
}