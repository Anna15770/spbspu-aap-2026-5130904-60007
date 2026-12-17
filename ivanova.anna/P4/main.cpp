#include <iostream>
#include <cstring>
#include <cctype>
#include <cstdlib>

namespace ivanova{

    int seq_sym(const char* str, size_t len) {
        if (str == nullptr || len < 2) {
            return 0;
        }

        for (size_t i = 1; i < len; ++i) {
            if (str[i] == str[i - 1]) {
                return 1;
            }
        }
        return 0;
    }

}

int main() {
    const size_t MAX_LEN = 10000;
    char buffer[MAX_LEN];
    if (!std::cin.getline(buffer, MAX_LEN)) {
        std::cerr << "Error" << std::endl;
        return 1;
    }

    if (std::cin.fail()) {
        std::cerr << "Error: empty string too long" << std::endl;
        return 1;
    }

    int result = ivanova::seq_sym(buffer, std::strlen(buffer));
    std::cout << result << std::endl;

    return 0;
}
