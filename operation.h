#pragma once

#include <filesystem>
#include <fstream>
#include <variant>
#include "collection.h"

class Operation
{
public:
    Operation() = default;

    virtual bool execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const;

    virtual ~Operation() = default;

    static Operation *getOperation(std::istream &ifs);
};

class OperationKeyValue : public Operation
{
protected:
    std::string key;
    std::variant<int, std::string> value;

public:
    OperationKeyValue(std::istream &ifs);

    virtual bool execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const override;

    virtual ~OperationKeyValue() = default;
};

class OperationSET : public OperationKeyValue
{
public:
    OperationSET(std::istream &ifs) : OperationKeyValue(ifs) {}

    bool execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const override;

    ~OperationSET() = default;
};

class OperationPUSH : public OperationKeyValue
{
public:
    OperationPUSH(std::istream &ifs) : OperationKeyValue(ifs) {}

    bool execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const override;

    ~OperationPUSH() = default;
};

class OperationINC : public OperationKeyValue
{
public:
    OperationINC(std::istream &ifs) : OperationKeyValue(ifs) {}

    bool execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const override;

    ~OperationINC() = default;
};

class OperationDEL : public Operation
{
private:
    std::string key;

public:
    OperationDEL(std::istream &ifs);

    bool execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const override;

    ~OperationDEL() = default;
};