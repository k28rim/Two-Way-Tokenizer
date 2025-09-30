#include "tokenize.h"
#include <iostream>
#include <cctype> // For isalpha function
#include <fstream>

void BidirectionalHashTable::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    
    std::string word;
    bool inserted = false; 
    while (file >> word) {
        if (insert(word)) {
            inserted = true;
        }
    }

    if (inserted) {
        std::cout << "success" << std::endl;
    } else {
        std::cout << "failure" << std::endl;
    }

    file.close();
}

unsigned BidirectionalHashTable::hash(const std::string &str) const {
    unsigned ans = 0;
    for (char c : str)
        ans = ans * 29 + c;
    return ans % capacity;
}

BidirectionalHashTable::BidirectionalHashTable(size_t initialCapacity){
    capacity = initialCapacity; 
    size = 0; 
    table = new Node*[capacity];
    for (size_t i = 0; i < capacity; ++i)
        table[i] = nullptr;
}

BidirectionalHashTable::~BidirectionalHashTable() {
    for (size_t i = 0; i < capacity; ++i) {
        Node* current = table[i];
        while (current != nullptr) {
            Node* toDelete = current;
            current = current->getNext();
            delete toDelete;
        }
    }
    delete[] table;
}

bool BidirectionalHashTable::insert(const std::string& word) {
    for (char c : word) {
        if (!isalpha(c)) return false;
    }

    unsigned hashValue = hash(word);
    Node* &slot = table[hashValue];

    for (Node* current = slot; current != nullptr; current = current->getNext()) {
        if (current->getWord() == word)
            return false;
    }

    indexToWord.push_back(word);
    size_t token = indexToWord.size();
    slot = new Node(word, token, slot);
    ++size;

    if (double(size) / capacity >= 0.8){
        expand();
    }

    return true;
}

void BidirectionalHashTable::expand() {
    capacity *= 2;
    Node** newTable = new Node*[capacity];

    for (size_t i = 0; i < capacity; ++i)
        newTable[i] = nullptr;

    for (size_t i = 0; i < capacity/2; ++i) {
        Node* current = table[i];
        while (current != nullptr) {
            Node* next = current->getNext();
            unsigned newHashValue = hash(current->getWord());
            current->setNext(newTable[newHashValue]);
            newTable[newHashValue] = current;
            current = next;
        }
    }

    delete[] table;
    table = newTable;
}

std::string BidirectionalHashTable::retrieveWord(size_t token) const {
    if (token == 0 || token > indexToWord.size())
        return "N/A";
    return indexToWord[token - 1];
}

int BidirectionalHashTable::retrieveToken(const std::string& word) const {
    unsigned hashValue = hash(word);
    Node* current = table[hashValue];
    while (current != nullptr) {
        if (current->getWord() == word)
            return int(current->getToken());
        current = current->getNext();
    }
    return -1;
}

void BidirectionalHashTable::printChain(size_t index) const {
    if (index >= capacity || index < 0 || table[index]==nullptr)
        return;

    Node* current = table[index];
    while (current != nullptr) {
        std::cout << current->getWord() << " ";
        current = current->getNext();
    }
    std::cout << std::endl;
}
