    // include libraries here (STL not allowed)
    #include "tokenize.h"
    #include <iostream>
    #include <sstream>
    #include <string>

    int main() {
        std::string command;
        std::string line;

        // Skip the first line which is "create size"
        std::getline(std::cin, line);  // Read the create command line
        BidirectionalHashTable dictionary(stoi(line.substr(7))); // Default size can be adjusted if needed
        std::cout << "success" << std::endl;  // Print success for create command

        while (std::getline(std::cin, line)) {
            std::istringstream iss(line);
            iss >> command;

            if (command == "insert") {
                std::string word;
                iss >> word;
                std::cout << (dictionary.insert(word) ? "success" : "failure") << std::endl;
            } else if (command == "load") {
                std::string filename;
                iss >> filename;
                dictionary.loadFromFile(filename);
            } else if (command == "tok_all") {
                std::string word;
                while (iss >> word) {
                    std::cout << dictionary.retrieveToken(word) << " ";
                }
                std::cout << std::endl;
            } else if (command == "tok") {
                std::string word;
                iss >> word;
                std::cout << dictionary.retrieveToken(word) << std::endl;  // Output token for a single word
            } else if (command == "ret_all") {
                std::string token;
                while (iss >> token) {
                    std::cout << dictionary.retrieveWord(std::stoi(token)) << " ";
                }
                std::cout << std::endl;
            } else if (command == "ret") {
                int token;
                iss >> token;
                std::cout << dictionary.retrieveWord(token) << std::endl;  // Output word for a single token
            } else if (command == "print") {
                size_t index;
                iss >> index;
                dictionary.printChain(index);
            } else if (command == "exit") {
                break;
            }
        }

        return 0;
    }