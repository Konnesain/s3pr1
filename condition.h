#pragma once

#include <string>
#include <variant>
#include "array.h"
#include "collection.h"

enum class ConditionState
{
    TRUE,
    FALSE,
    UNKNOWN
};

class Condition
{
protected:
    ConditionState state;

public:
    Condition();

    virtual void reset();

    virtual ConditionState check(const Collection &col); 

    virtual ~Condition() = default;

    static Condition *getCondition(std::istream &ifs);
};

class NoCondition : public Condition
{
public:
    NoCondition();

    void reset() override;

    ConditionState check(const Collection &col) override;

    ~NoCondition() override = default;
};

class ConditionNOT : public Condition
{
private:
    Condition *other;

public:
    ConditionNOT(std::istream &ifs);

    void reset() override;

    ConditionState check(const Collection &col) override;

    ~ConditionNOT() override;
};

class ConditionKeyValue : public Condition
{
protected:
    std::string key;
    
    std::variant<int, std::string> value;
public:
    ConditionKeyValue(const std::string &key, const std::variant<int, std::string> &value);

    virtual ~ConditionKeyValue() override = default;
    
    virtual ConditionState check(const Collection &col) override; 
};

class ConditionEQ : public ConditionKeyValue
{
public:
    ConditionEQ(const std::string &key, const std::variant<int, std::string> &value) : ConditionKeyValue(key, value) {};

    ~ConditionEQ() override = default;

    ConditionState check(const Collection &col) override;
};

class ConditionNE : public ConditionKeyValue
{
public:
    ConditionNE(const std::string &key, const std::variant<int, std::string> &value) : ConditionKeyValue(key, value) {};

    ~ConditionNE() override = default;

    ConditionState check(const Collection &col) override;
};

class ConditionGT : public ConditionKeyValue
{
public:
    ConditionGT(const std::string &key, const std::variant<int, std::string> &value) : ConditionKeyValue(key, value) {};

    ~ConditionGT() override = default;

    ConditionState check(const Collection &col) override;
};

class ConditionLT : public ConditionKeyValue
{
public:
    ConditionLT(const std::string &key, const std::variant<int, std::string> &value) : ConditionKeyValue(key, value) {};

    ~ConditionLT() override = default;

    ConditionState check(const Collection &col) override;
};

class ConditionGTE : public ConditionKeyValue
{
public:
    ConditionGTE(const std::string &key, const std::variant<int, std::string> &value) : ConditionKeyValue(key, value) {};

    ~ConditionGTE() override = default;

    ConditionState check(const Collection &col) override;
};

class ConditionLTE : public ConditionKeyValue
{
public:
    ConditionLTE(const std::string &key, const std::variant<int, std::string> &value) : ConditionKeyValue(key, value) {};

    ~ConditionLTE() override = default;

    ConditionState check(const Collection &col) override;
};

class ConditionIN : public Condition
{
public:
    std::string key;

    Array<std::variant<int, std::string>> values;
public:
    ConditionIN(const std::string &tag, std::istream &ifs);

    ~ConditionIN() override = default;

    ConditionState check(const Collection &col) override;
};

class ConditionArray : public Condition
{
protected:
    Array<Condition *> conditions;

    void deleteConditions();

public:
    ConditionArray(std::istream &ifs);

    void reset() override;

    virtual ~ConditionArray() override;

    virtual ConditionState check(const Collection &col) override;
};

class ConditionAND : public ConditionArray
{
public:
    ConditionAND(std::istream &ifs) : ConditionArray(ifs) {};

    ~ConditionAND() override = default;

    ConditionState check(const Collection &col) override;
};

class ConditionOR : public ConditionArray
{
public:
    ConditionOR(std::istream &ifs) : ConditionArray(ifs) {};

    ~ConditionOR() override = default;

    ConditionState check(const Collection &col) override;
};