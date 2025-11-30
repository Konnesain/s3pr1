#include "condition.h"

Condition::Condition() : state(ConditionState::UNKNOWN) {}

ConditionState Condition::check(const Collection &col)
{
    return ConditionState::UNKNOWN;
}

ConditionState NoCondition::check(const Collection &col)
{
    return this->state;
}

ConditionState ConditionNOT::check(const Collection &col)
{
    if(this->state == ConditionState::UNKNOWN)
    {
        switch(this->other->check(col))
        {
            case ConditionState::TRUE:
            {
                this->state = ConditionState::FALSE;
                break;
            }
            case ConditionState::FALSE:
            {
                this->state = ConditionState::TRUE;
                break;
            }
            case ConditionState::UNKNOWN:
            {
                this->state = ConditionState::UNKNOWN;
                break;
            }
        }
    }
    return this->state;
}

ConditionState ConditionKeyValue::check(const Collection &col)
{
    return ConditionState::UNKNOWN;
}

ConditionState ConditionEQ::check(const Collection &col)
{
    if(this->state == ConditionState::UNKNOWN)
    {
        std::variant<int, std::string> *item = col.get(this->key);
        if(item != nullptr)
        {
            if(*item == this->value)
            {
                this->state = ConditionState::TRUE;
            }
            else
            {
                this->state = ConditionState::FALSE;
            }
        }
    }
    return this->state;
}

ConditionState ConditionNE::check(const Collection &col)
{
    if(this->state == ConditionState::UNKNOWN)
    {
        std::variant<int, std::string> *item = col.get(this->key);
        if(item != nullptr)
        {
            if(*item != this->value)
            {
                this->state = ConditionState::TRUE;
            }
            else
            {
                this->state = ConditionState::FALSE;
            }
        }
    }
    return this->state;
}

ConditionState ConditionGT::check(const Collection &col)
{
    if(this->state == ConditionState::UNKNOWN)
    {
        std::variant<int, std::string> *item = col.get(this->key);
        if(item != nullptr)
        {
            if(item->index() == this->value.index())
            {
                if(*item > this->value)
                {
                    this->state = ConditionState::TRUE;
                }
                else
                {
                    this->state = ConditionState::UNKNOWN;
                }
            }
            else
            {
                this->state = ConditionState::FALSE;
            }
        }
    }
    return this->state;
}

ConditionState ConditionGTE::check(const Collection &col)
{
    if(this->state == ConditionState::UNKNOWN)
    {
        std::variant<int, std::string> *item = col.get(this->key);
        if(item != nullptr)
        {
            if(item->index() == this->value.index())
            {
                if(*item >= this->value)
                {
                    this->state = ConditionState::TRUE;
                }
                else
                {
                    this->state = ConditionState::UNKNOWN;
                }
            }
            else
            {
                this->state = ConditionState::FALSE;
            }
        }        
    }
    return this->state;
}

ConditionState ConditionLT::check(const Collection &col)
{
    if(this->state == ConditionState::UNKNOWN)
    {
        std::variant<int, std::string> *item = col.get(this->key);
        if(item != nullptr)
        {
            if(item->index() == this->value.index())
            {
                if(*item < this->value)
                {
                    this->state = ConditionState::TRUE;
                }
                else
                {
                    this->state = ConditionState::UNKNOWN;
                }
            }
            else
            {
                this->state = ConditionState::FALSE;
            }
        }        
    }
    return this->state;
}

ConditionState ConditionLTE::check(const Collection &col)
{
    if(this->state == ConditionState::UNKNOWN)
    {
        std::variant<int, std::string> *item = col.get(this->key);
        if(item != nullptr)
        {
            if(item->index() == this->value.index())
            {
                if(*item <= this->value)
                {
                    this->state = ConditionState::TRUE;
                }
                else
                {
                    this->state = ConditionState::UNKNOWN;
                }
            }
            else
            {
                this->state = ConditionState::FALSE;
            }
        }        
    }
    return this->state;
}

ConditionState ConditionIN::check(const Collection &col)
{
    if(this->state == ConditionState::UNKNOWN)
    {
        std::variant<int, std::string> *item = col.get(this->key);
        if(item != nullptr)
        {
            bool result = false;
            for(size_t i = 0; i < this->values.getSize(); i++)
            {
                if(*item == this->values.get(i))
                {
                    result = true;
                    break;
                }
            }
            if(result)
            {
                this->state = ConditionState::TRUE;
            }
            else
            {
                this->state = ConditionState::FALSE;
            }
        }
        else
        {
            this->state = ConditionState::UNKNOWN;
        }
    }
    return this->state;
}

ConditionState ConditionArray::check(const Collection &col)
{
    return ConditionState::UNKNOWN;
}

ConditionState ConditionAND::check(const Collection &col)
{
    if(this->state == ConditionState::UNKNOWN)
    {
        bool result = true;
        bool foundUnknown = false;
        for(size_t i = 0; i < this->conditions.getSize(); i++)
        {
            switch(this->conditions.get(i)->check(col))
            {
                case ConditionState::TRUE:
                {
                    result = result && true;
                    break;
                }
                case ConditionState::FALSE:
                {
                    result = result && false;
                    break;
                }
                case ConditionState::UNKNOWN:
                {
                    result = result && false;
                    foundUnknown = true;
                    break;
                }
            }
        }
        if(!foundUnknown)
        {
            if(result)
            {
                this->state = ConditionState::TRUE;
            }
            else
            {
                this->state = ConditionState::FALSE;
            }
        }
    }
    return this->state;
}

ConditionState ConditionOR::check(const Collection &col)
{
    if(this->state == ConditionState::UNKNOWN)
    {
        bool result = false;
        bool foundUnknown = false;
        for(size_t i = 0; i < this->conditions.getSize(); i++)
        {
            switch(this->conditions.get(i)->check(col))
            {
                case ConditionState::TRUE:
                {
                    result = result || true;
                    break;
                }
                case ConditionState::FALSE:
                {
                    result = result || false;
                    break;
                }
                case ConditionState::UNKNOWN:
                {
                    result = result || false;
                    foundUnknown = true;
                    break;
                }
            }
        }
        if(!foundUnknown)
        {
            if(result)
            {
                this->state = ConditionState::TRUE;
            }
            else
            {
                this->state = ConditionState::FALSE;
            }
        }
    }
    return this->state;
}

ConditionNOT::~ConditionNOT()
{
    delete this->other;
}

void ConditionArray::deleteConditions()
{
    for(size_t i = 0; i < this->conditions.getSize(); i++)
    {
        delete this->conditions.get(i);
    }
}

ConditionArray::~ConditionArray()
{
    deleteConditions();
}

NoCondition::NoCondition()
{
    this->state = ConditionState::TRUE;
}

ConditionNOT::ConditionNOT(std::istream &ifs) : other(Condition::getCondition(ifs)) {}

ConditionKeyValue::ConditionKeyValue(const std::string &key, const std::variant<int, std::string> &value)
: key(key), value(value) {}

ConditionIN::ConditionIN(const std::string &tag, std::istream &ifs)
: key(tag), values(Array<std::variant<int ,std::string>>())
{
    readVariantArray(ifs, this->values);
}

ConditionArray::ConditionArray(std::istream &ifs) : conditions(Array<Condition *>())
{
    checkNextChar(ifs, '[');
    try
    {
        while(nextCharPeek(ifs) != ']')
        {
            this->conditions.add(Condition::getCondition(ifs));
            char nc = nextChar(ifs);
            if(nc == ']')
            {
                break;
            }
            else if(nc != ',')
            {
                throw std::runtime_error("bad json variant array");
            }
        }
    } catch(...)
    {
        deleteConditions();
        throw;
    }
}


Condition* Condition::getCondition(std::istream &ifs)
{
    Condition *cond = nullptr;
    checkNextChar(ifs, '{');
    if(nextCharPeek(ifs) == '}')
    {
        nextChar(ifs);
        return new NoCondition();
    }
    std::string str = readString(ifs);
    checkNextChar(ifs, ':');
    try
    {
        if(str[0] == '$')
        {
            if(str == "$and")
            {
                cond = new ConditionAND(ifs);
            }
            else if(str == "$or")
            {
                cond = new ConditionOR(ifs);
            }
            else if(str == "$not")
            {
                cond = new ConditionNOT(ifs);
            }
            else
            {
                throw std::runtime_error("unknown operation " + str);
            }
        }
        else
        {
            char nc = nextCharPeek(ifs);
            if(nc == '{')
            {
                nextChar(ifs);
                std::string operation = readString(ifs);
                checkNextChar(ifs, ':');
                if(operation == "$in")
                {
                    cond = new ConditionIN(str, ifs);
                }
                else
                {
                    std::variant<int, std::string> value = readVariant(ifs);
                    if(operation == "$eq")
                    {
                        cond = new ConditionEQ(str, value);
                    }
                    else if(operation == "$ne")
                    {
                        cond = new ConditionNE(str, value);
                    }
                    else if(operation == "$gt")
                    {
                        cond = new ConditionGT(str, value);
                    }
                    else if(operation == "$lt")
                    {
                        cond = new ConditionLT(str, value);
                    }
                    else if(operation == "$gte")
                    {
                        cond = new ConditionGTE(str, value);
                    }
                    else if(operation == "$lte")
                    {
                        cond = new ConditionLTE(str, value);
                    }
                    else
                    {
                        throw std::runtime_error("unknown operation " + operation);
                    }
                }
                checkNextChar(ifs, '}');
            }
            else
            {
                cond = new ConditionEQ(str, readVariant(ifs));
            }
        }
        checkNextChar(ifs, '}');
    } catch(...)
    {
        delete cond;
        throw;
    }
    return cond;
}

void Condition::reset()
{
    this->state = ConditionState::UNKNOWN;
};

void NoCondition::reset()
{
    this->state = ConditionState::TRUE;
}

void ConditionNOT::reset()
{
    this->other->reset();
    this->state = ConditionState::UNKNOWN;
};

void ConditionArray::reset()
{
    for(size_t i = 0; i < this->conditions.getSize(); i++)
    {
        this->conditions.get(i)->reset();
    }
    this->state = ConditionState::UNKNOWN;
}