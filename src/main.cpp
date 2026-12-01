#include <iostream>
#include "kv/version.hpp"

int main() {
    std::cout << "kvserver " << kv::version() << "\n";
    return 0;
}