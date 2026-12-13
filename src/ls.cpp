#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <filesystem>
#include <locale>
#include <ranges>
#include <vector>
#include <sys/stat.h>
#include <pwd.h>    
#include <grp.h> 
#include <unistd.h>
#include <sys/ioctl.h>

bool show_hidden = false;
bool dir_mod = false;
bool show_almost = false;
bool detailed = false;
bool time_access = false;
bool time_meta = false;
bool one_per_line = false;
bool piped = false;
bool indic = false;



std::string blue(std::string s) {
    if(!piped) return "\x1b[0;38;5;75;49m" + s + "\x1b[0m";
    else return s;
}

std::string yellow(std::string s) {
    if(!piped) return "\x1b[0;38;5;11;49m" + s + "\x1b[0m";
    else return s;
}

std::string green(std::string s) {
    if(!piped) return "\x1b[32;49m" + s + "\x1b[0m";
    else return s;
}

std::string magenta(std::string s) {
    if(!piped) return "\x1b[32;49m" + s + "\x1b[0m";
    else return s;
}

std::string cyan(std::string s) {
    if(!piped) return "\x1b[36m" + s + "\x1b[0m";
    else return s;
}

std::string brown(std::string s) {
    if(!piped) return "\033[1;38;5;88m" + s + "\033[0m";
    else return s;
}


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

bool is_exec(std::string path) {
    std::string perms_ = perms(path);
    if(perms_.contains('x')) return true;
    else return false;
}


std::string indicator(const std::string& path) {
    std::string fname = std::filesystem::path(path).filename().string();
    if(!indic) return fname;
    auto st = std::filesystem::symlink_status(path);
    if(std::filesystem::is_symlink(st)) return fname + "@";
    if(std::filesystem::is_directory(st)) return fname + "/";
    if(std::filesystem::is_socket(st)) return fname + "=";
    if(std::filesystem::is_fifo(st)) return fname + "|";
    if(std::filesystem::is_regular_file(st) && is_exec(path)) return fname + "*";
    return fname;
}


std::string choose_color(const std::string& path) {
    const std::string fname = indicator(path);
    auto st = std::filesystem::symlink_status(path);
    if(std::filesystem::is_symlink(st)) return cyan(fname);
    if(std::filesystem::is_directory(st)) return blue(fname);
    if(std::filesystem::is_socket(st)) return magenta(fname);
    if(std::filesystem::is_fifo(st)) return brown(fname);
    if(std::filesystem::is_regular_file(st) && is_exec(path)) return green(fname);
    if(std::filesystem::is_regular_file(st)) return yellow(fname);
    return fname;
}



size_t term_width() {
    struct winsize w;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_col > 0) return w.ws_col;
    return 80;
}

void print(std::vector<std::string>& v) {
    if (v.empty()) return;

    if (one_per_line || piped) {
        for (auto& p : v) std::cout << choose_color(p) << '\n';
        return;
    }


    std::vector<size_t> len;
    for (auto& p : v) {
        size_t n = 0;
        for (unsigned char ch : indicator(p)) if ((ch & 0xC0) != 0x80) n++;
        len.push_back(n);
    }

    const size_t gap = 2, width = term_width();
    size_t cols = 1, rows = v.size();
    std::vector<size_t> col_w;
    for (size_t try_cols = std::min(v.size(), width / (gap + 1)); try_cols >= 1; try_cols--) {
        size_t try_rows = (v.size() + try_cols - 1) / try_cols;
        std::vector<size_t> w(try_cols, 0);
        size_t total = 0;
        for (size_t i = 0; i < v.size(); i++) w[i / try_rows] = std::max(w[i / try_rows], len[i]);
        for (size_t c = 0; c < try_cols; c++) total += w[c] + (c + 1 < try_cols ? gap : 0);
        if (total <= width || try_cols == 1) {
            cols = try_cols; rows = try_rows; col_w = w;
            break;
        }
    }

    for (size_t r = 0; r < rows; r++) {
        for (size_t c = 0; c < cols; c++) {
            size_t i = c * rows + r;
            if (i >= v.size()) break;
            std::cout << choose_color(v[i]);
            if (i + rows < v.size())
                std::cout << std::string(col_w[c] - len[i] + gap, ' ');
        }
        std::cout << '\n';
    }
}

void print_detailed(std::vector<std::string>& v) {
    for(uint64_t i=0;i<v.size();i++) {
        std::string& path = v[i];
        std::string fname = choose_color(path);
        auto entry = std::filesystem::path(v[i]);
        struct stat s;
        if (lstat(path.c_str(), &s) == -1) {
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
        auto st = std::filesystem::symlink_status(path);
        if(std::filesystem::is_symlink(st)) {
            if(size <= 1000) {
                std::cout << perms(path) << ' ' << green(std::to_string(size) + "B ") << pw->pw_name << " " << buffer << ' ' << fname << '\n';
            } else if(size <= (1000*1000)) {
                std::cout << perms(path) << ' ' << green(std::to_string(size_kb) + "KB ") << pw->pw_name << " " << buffer << ' ' << fname << '\n';
            } else if(size <= (1000*1000*1000)) {
                std::cout << perms(path) << ' ' << green(std::to_string(size_mb) + "MB ") << pw->pw_name << " " << buffer << ' ' << fname << '\n';
            } else {
                std::cout << perms(path) << ' ' << green(std::to_string(size_gb) + "GB ") << pw->pw_name << " " << buffer << ' ' << fname << '\n';
            }
        }
        else if(std::filesystem::is_directory(st)) {
            std::cout << perms(path) << ' ' << "- " << pw->pw_name << " " << fname << '\n';
        }
        else if(std::filesystem::is_socket(st)) {
            std::cout << perms(path) << ' ' << "- " << pw->pw_name << " " << fname << '\n';
        }
        else if(std::filesystem::is_fifo(st)) {
            std::cout << perms(path) << ' ' << "- " << pw->pw_name << " " << fname << '\n';
        }
        else {
            if(size <= 1000) {
                std::cout << perms(path) << ' ' << green(std::to_string(size) + "B ") << pw->pw_name << " " << buffer << ' ' << fname << '\n';
            } else if(size <= (1000*1000)) {
                std::cout << perms(path) << ' ' << green(std::to_string(size_kb) + "KB ") << pw->pw_name << " " << buffer << ' ' << fname << '\n';
            } else if(size <= (1000*1000*1000)) {
                std::cout << perms(path) << ' ' << green(std::to_string(size_mb) + "MB ") << pw->pw_name << " " << buffer << ' ' << fname << '\n';
            } else {
                std::cout << perms(path) << ' ' << green(std::to_string(size_gb) + "GB ") << pw->pw_name << " " << buffer << ' ' << fname << '\n';
            }
        }
    
    }
}

void sorting(std::vector<std::string>& v, const std::string& s) {
    v.push_back(s);
    std::sort(v.begin(), v.end(), std::locale(""));
}

int main(int argc, char* argv[]) {
    //std::string dir = ".";
    if(!isatty(STDOUT_FILENO)) piped = true;
    std::vector<std::string> dirs;
    for(int i=1;i<argc;i++) {
        std::string arg_ = argv[i];
        if(arg_.starts_with('-')) {
            const std::string arg = arg_.substr(1);
            for(auto& x : arg) {
                if(x=='l') detailed = true;
                else if(x=='c'&&!time_access) time_meta = true;
                else if(x=='u'&&!time_meta) time_access = true;
                else if(x=='a') { show_hidden = true; show_almost = false; }
                else if(x=='A'&&!show_hidden) show_almost = true;
                else if(x=='d') dir_mod = true;
                else if(x=='h') {continue;}
                else if(x=='1') one_per_line = true;
                else if(x=='F') indic = true;
            }
        }
        else {
            if(!std::filesystem::exists(arg_)) {
                std::cerr << "'" << arg_ << "' doesnt exists\n";
                return 1;
            }
            dirs.push_back(arg_);
        }
    }
    if (dirs.empty()) {
        dirs.push_back(".");
    }

    bool processed = false;
    for(const auto& [i, dir] : std::ranges::views::enumerate(dirs)) {
        if(std::filesystem::is_directory(dir)) {
            if(dir_mod) {
                std::cout << blue(dir) << '\n';
                continue;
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
            if(dirs.size()>1) std::cout << dir << ":\n";
            if(!detailed) {
                print(v);
            }
            else {
                print_detailed(v);
            }
            if(i + 1 < std::ssize(dirs)&&!processed) std::cout << "\n";
            v.clear();
        } else {
            if(processed) continue;
            if(dir_mod) {
                std::cout << choose_color(dir) << '\n';
                continue;
            }
            std::vector<std::string> v;

            std::vector<std::string> files;
            processed = true;
            if(show_almost) show_hidden = true;
            for(auto &x : dirs) {
                if(std::filesystem::is_regular_file(x)) {
                    std::string fname = x;
                    std::string fname_clean = std::filesystem::path(x).filename().string();
                    if((fname_clean.at(0)=='.') && !show_hidden) continue;
                    else sorting(v, fname);
                }
            }

            if(!detailed) {
                print(v);
            }
            else {
                print_detailed(v);
            }
            if(i + 1 < std::ssize(dirs)) std::cout << "\n";
            v.clear();
        }
    }
}