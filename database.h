#pragma once
#include <string>
#include <variant>
#include <iostream>
#include <fstream>
#include "collection.h"
#include <filesystem>
#include "jsonhelper.h"
#include "condition.h"
#include "array.h"
#include "operation.h"

class Database
{
private:
    std::filesystem::path path;//const

    size_t tuples_limit;//const

    Array<std::string> collections;

    bool checkCondition(const std::filesystem::path &collection, Condition &cond) const;

    void printCollection(const std::filesystem::path &collection, const Array<std::string> &projection) const;

    bool readWriteCollections(std::istream &ifs);

    void generateInfoFile();

public:
    std::string name;//const

    Database(const std::string &name, const size_t tuples_limit, const std::filesystem::path &path);

    Database(const std::filesystem::path &path);

    ~Database() = default;

    //find

    bool find(const std::string &condition, const std::string &projection, const size_t amount) const;

    bool find_one(const std::string &condition, const std::string &projection) const;

    bool find_many(const std::string &condition, const std::string &projection) const;

    //insert

    bool insert(const std::string &collection);

    //update

    bool update(const std::string &condition, const std::string &request, const size_t amount);

    bool update_one(const std::string &condition, const std::string &request);

    bool update_many(const std::string &condition, const std::string &request);

    //remove

    bool remove(const std::string &condition, const size_t amount);

    bool remove_one(const std::string &condition);

    bool remove_many(const std::string &condition);

    void saveToFile(const std::string &file) const;
};