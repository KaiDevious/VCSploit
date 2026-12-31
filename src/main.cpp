#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <unistd.h>

int main() {
    const char* home = std::getenv("HOME");
    if (!home || !*home) {
        std::cerr << "VCSploit: HOME is not set; refusing to guess a write location.\n";
        return 1;
    }

    std::string output = std::string(home) + "/VCSploit-proof.txt";
    std::ofstream file(output);
    if (!file) {
        std::cerr << "VCSploit: could not create proof file in the user home directory.\n";
        return 1;
    }

    file << "VCSploit 0.1.0 native execution test passed.\n";
    file << "This file was created by a normal-user Homebrew application.\n";
    file.close();

    std::cout << "VCSploit native test passed. Proof: " << output << "\n";
    return 0;
}
