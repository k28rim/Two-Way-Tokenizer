#include <iostream>
#include <string>
#include <vector>

class Node {
private:
    std::string word;
    size_t token;
    Node* next;

public:
    Node(const std::string& w, size_t t, Node* n = nullptr){
        word = w; 
        token = t;
        next = n; 
    }

    std::string getWord() { 
        return word; 
    }
    size_t getToken() { 
        return token; 
    }
    Node* getNext() { 
        return next; 
    }

    void setNext(Node* n) { 
        next = n; 
    }
};

class BidirectionalHashTable {
private:
    Node** table;  // Array of Node pointers for the hash table
    std::vector<std::string> indexToWord; // For token-to-word mapping
    size_t capacity;
    size_t size;

    void expand();
    unsigned hash(const std::string &str) const;

public:
    BidirectionalHashTable(size_t initialCapacity);
    ~BidirectionalHashTable();
    bool insert(const std::string& word);
    std::string retrieveWord(size_t token) const;
    int retrieveToken(const std::string& word) const;
    void printChain(size_t index) const;
    void loadFromFile(const std::string& filename);
};
