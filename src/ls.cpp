#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <filesystem>
#include <locale>
#include <vector>
#include <sys/stat.h>
#include <pwd.h>    
#include <grp.h> 

bool show_hidden = false;
bool dir_mod = false;
bool show_almost = false;
bool detailed = false;
bool time_access = false;
bool time_meta = false;


#define blue(str) "\x1b[0;38;5;75;49m" + str + "\x1b[0m"
#define yellow(str) "\x1b[0;38;5;11;49m" + str + "\x1b[0m"
#define green(str) "\x1b[32;49m" + str + "\x1b[0m"

std::string perms(std::string& path) {
    auto entry = std::filesystem::path(path);
    std::string perms;

    auto permis = std::filesystem::status(path).permissions();

    if(std::filesystem::is_directory(path)) perms += "d";
    else if(std::filesystem::is_regular_file(path)) perms += ".";
    else if(std::filesystem::is_symlink(path)) perms += "l";

    if((permis & std::filesystem::perms::owner_read) != std::filesystem::perms::none) {
        perms += "r";
    } else {
        perms += "-";
    }

    if((permis & std::filesystem::perms::owner_write) != std::filesystem::perms::none) {
        perms += "w";
    } else {
        perms += "-";
    }

    if((permis & std::filesystem::perms::owner_exec) != std::filesystem::perms::none) {
        perms += "x";
    } else {
        perms += "-";
    }

    if((permis & std::filesystem::perms::group_read) != std::filesystem::perms::none) {
        perms += "r";
    } else {
        perms += "-";
    }

    if((permis & std::filesystem::perms::group_write) != std::filesystem::perms::none) {
        perms += "w";
    } else {
        perms += "-";
    }

    if((permis & std::filesystem::perms::group_exec) != std::filesystem::perms::none) {
        perms += "x";
    } else {
        perms += "-";
    }

    if((permis & std::filesystem::perms::others_read) != std::filesystem::perms::none) {
        perms += "r";
    } else {
        perms += "-";
    }

    if((permis & std::filesystem::perms::others_write) != std::filesystem::perms::none) {
        perms += "w";
    } else {
        perms += "-";
    }

    if((permis & std::filesystem::perms::others_exec) != std::filesystem::perms::none) {
        perms += "x";
    } else {
        perms += "-";
    }
    return perms;
}


void print(std::vector<std::string>& v) {
    for(uint64_t i=0;i<v.size();i++) {
        const std::string& path = v[i];
        std::string fname = std::filesystem::path(path).filename().string();
        auto entry = std::filesystem::path(v[i]);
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

void print_detailed(std::vector<std::string>& v) {
    for(uint64_t i=0;i<v.size();i++) {
        std::string& path = v[i];
        std::string fname = std::filesystem::path(path).filename().string();
        auto entry = std::filesystem::path(v[i]);
        struct stat s;
        if (stat(path.c_str(), &s) == -1) {
            perror("stat failed");
            std::exit(1);
        }
        struct passwd *pw = getpwuid(s.st_uid);
        uint64_t size = s.st_size;
        uint64_t size_kb = size / 1000;
        uint64_t size_mb = size_kb / 1000;
        uint64_t size_gb = size_mb / 1000;

        std::tm* local_tm = std::localtime(&s.st_mtime);

        char buffer[64];
        if (!time_access && !time_meta && (!local_tm || !std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local_tm))) {
            std::cerr << "error in getting last modification time\n";
            exit(1);
        }

        if(time_access) {
            local_tm = std::localtime(&s.st_atim.tv_sec);
            if (!local_tm || !std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local_tm)) {
                std::cerr << "error in getting last access time\n";
                exit(1);
            }
        }

        if(time_meta) {
            local_tm = std::localtime(&s.st_ctim.tv_sec);
            if (!local_tm || !std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", local_tm)) {
                std::cerr << "error in getting last metadate change time\n";
                exit(1);
            }
        }

        
        if(std::filesystem::is_directory(path)) {
            std::cout << perms(path) << ' ' << "- " << pw->pw_name << " " << blue(fname) << '\n';
        } else if(std::filesystem::is_regular_file(path)) {
            if(size <= 1000) {
                std::cout << perms(path) << ' ' << green(std::to_string(size) + "B ") << pw->pw_name << " " << buffer << ' ' << yellow(fname) << '\n';
            } else if(size <= (1000*1000)) {
                std::cout << perms(path) << ' ' << green(std::to_string(size_kb) + "KB ") << pw->pw_name << " " << buffer << ' ' << yellow(fname) << '\n';
            } else if(size <= (1000*1000*1000)) {
                std::cout << perms(path) << ' ' << green(std::to_string(size_mb) + "MB ") << pw->pw_name << " " << buffer << ' ' << yellow(fname) << '\n';
            } else {
                std::cout << perms(path) << ' ' << green(std::to_string(size_gb) + "GB ") << pw->pw_name << " " << buffer << ' ' << yellow(fname) << '\n';
            }
        } else {
            std::cout << perms(path) << ' ' << "- " << pw->pw_name << " " << buffer << ' ' << fname << '\n';
        }
    }
}

void sorting(std::vector<std::string>& v, const std::string& s) {
    v.push_back(s);
    std::sort(v.begin(), v.end(), std::locale(""));
}

int main(int argc, char* argv[]) {
    std::string dir = ".";
    for(int i=1;i<argc;i++) {
        std::string arg_ = argv[i];
        if(arg_.starts_with('-')) {
            const std::string arg = arg_.substr(1);
            for(auto& x : arg) {
                if(x=='l') detailed = true;
                else if(x=='c'&&detailed&&!time_access) time_meta = true;
                else if(x=='u'&&detailed&!time_meta) time_access = true;
                else if(x=='a') { show_hidden = true; show_almost = false; }
                else if(x=='A'&&!show_hidden) show_almost = true;
                else if(x=='d') dir_mod = true;
                else if(x=='h') {continue;}
            }
        }
        else {
            dir = arg_;
        }
    }
    if(std::filesystem::is_directory(dir)&&dir_mod) {
        std::cout << blue(dir) << '\n';
        return 0;
    }
    std::vector<std::string> v;
    if(show_hidden&&!show_almost) {
        v.push_back(dir + "/.");
        v.push_back(dir + "/..");
    }

    if(show_almost) show_hidden = true;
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
    if(!detailed) {
        print(v);
        std::cout << '\n';
    }
    else {
        print_detailed(v);
    }
}