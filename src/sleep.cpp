#include <chrono>
#include <iostream>
#include <string>
#include <thread>

int main(int argc, char* argv[]) {
    uint64_t s = 0;
    for(int i=1;i<argc;i++) {
        std::string arg = argv[i];
        try {
            s += std::stoull(arg);
        } catch(...) {
            std::cerr << "Usage: sleep [seconds]\n";
            return 1;
        }
    }

    std::this_thread::sleep_for(std::chrono::seconds(s));
    return 0;
}