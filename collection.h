#pragma once
#include <string>
#include <variant>
#include <fstream>
#include "jsonhelper.h"
#include <filesystem>

#include <iostream>
#include "array.h"

class Collection
{
private:

    const double MAX_LOAD = 1;

    struct Node
    {
        Node *next;

        std::string key;
        
        std::variant<int, std::string> value;

        Node(const std::string &key, const std::variant<int, std::string> &value);
    };

    Node **chains;

    void initializeChains();

    void deleteChains(Node **chains, const size_t chainsSize);

    void destruct();

    void resize();

    size_t hash(const std::string &key) const;

    void readNodes(std::istream &ifs);

    bool pushNoCheck(const std::string &key, const std::variant<int, std::string> &value);

    std::string name;

    size_t size;

    size_t capacity;

public:

    Collection(const std::string &name, const size_t capacity = 1);

    ~Collection();

    bool push(const std::string &key, const std::variant<int, std::string> &value);

    bool increment(const std::string &key, const std::variant<int, std::string> &value);

    bool set(const std::string &key, const std::variant<int, std::string> &value);

    bool remove(const std::string &key);

    std::variant<int, std::string> *get(const std::string &key) const;

    bool contains(const std::string &key) const;

    void clear();

    std::string getName() const;

    int getSize() const;

    void writeToFile(const std::filesystem::path &file) const;

    void print() const;
};

bool readPartOfCollection(std::istream &ifs, Collection *&col, const size_t fieldAmount);