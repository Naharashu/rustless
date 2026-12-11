#include <iostream>
#include <filesystem>

int main() {
    std::cerr << std::filesystem::current_path() << '\n';
    return 0;
}