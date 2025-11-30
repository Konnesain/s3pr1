#include "operation.h"

OperationKeyValue::OperationKeyValue(std::istream &ifs)
{
    checkNextChar(ifs, '{');
    this->key = readString(ifs);
    checkNextChar(ifs, ':');
    this->value = readVariant(ifs);
    checkNextChar(ifs, '}');
}

OperationDEL::OperationDEL(std::istream &ifs)
{
    checkNextChar(ifs, '{');
    this->key = readString(ifs);
    checkNextChar(ifs, '}');
}

bool Operation::execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const
{
    return true;
}

bool OperationKeyValue::execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const
{
    return false;
}

bool OperationSET::execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const
{
    for(size_t i = 1;; i++)
    {
        std::filesystem::path part = collectionPath / (std::to_string(i) + ".json");
        if(std::filesystem::exists(part))
        {
            if(!std::filesystem::is_regular_file(part))
            {
                throw std::runtime_error("corrupted database");
            }

            Collection *col = nullptr;
            std::ifstream ifs(part);
            try
            {
                checkNextChar(ifs, '{');
                if(!readPartOfCollection(ifs, col, tuples_limit))
                {
                    throw std::runtime_error("");
                }
                checkNextChar(ifs, '}');
            } catch(std::runtime_error &e)
            {
                ifs.close();
                delete col;
                throw std::runtime_error("corrupted database " + std::string(e.what()));
            }
            ifs.close();
            if(col->contains(this->key))
            {
                if(col->set(this->key, this->value))
                {
                    col->writeToFile(part);
                    delete col;
                    return true;
                }
                else
                {
                    delete col;
                    return false;
                }
            }
            delete col;
        }
        else
        {
            break;
        }
    }
    return false;
}

bool OperationINC::execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const
{
    for(size_t i = 1;; i++)
    {
        std::filesystem::path part = collectionPath / (std::to_string(i) + ".json");
        if(std::filesystem::exists(part))
        {
            if(!std::filesystem::is_regular_file(part))
            {
                throw std::runtime_error("corrupted database");
            }

            Collection *col = nullptr;
            std::ifstream ifs(part);
            try
            {
                checkNextChar(ifs, '{');
                if(!readPartOfCollection(ifs, col, tuples_limit))
                {
                    throw std::runtime_error("");
                }
                checkNextChar(ifs, '}');
            } catch(std::runtime_error &e)
            {
                ifs.close();
                delete col;
                throw std::runtime_error("corrupted database " + std::string(e.what()));
            }
            ifs.close();
            if(col->contains(this->key))
            {
                if(col->increment(this->key, this->value))
                {
                    col->writeToFile(part);
                    delete col;
                    return true;
                }
                else
                {
                    delete col;
                    return false;
                }
            }
            delete col;
        }
        else
        {
            break;
        }
    }
    return true;
}

bool OperationPUSH::execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const
{
    size_t pushIndex = 0;
    std::string name;
    for(size_t i = 1;; i++)
    {
        std::filesystem::path part = collectionPath / (std::to_string(i) + ".json");
        if(std::filesystem::exists(part))
        {
            if(!std::filesystem::is_regular_file(part))
            {
                throw std::runtime_error("corrupted database");
            }

            Collection *col = nullptr;
            std::ifstream ifs(part);
            try
            {
                checkNextChar(ifs, '{');
                if(!readPartOfCollection(ifs, col, tuples_limit))
                {
                    throw std::runtime_error("");
                }
                checkNextChar(ifs, '}');
            } catch(std::runtime_error &e)
            {
                ifs.close();
                delete col;
                throw std::runtime_error("corrupted database " + std::string(e.what()));
            }
            ifs.close();
            if(name != "")
            {
                name = col->getName();
            }
            if(col->getSize() < tuples_limit)
            {
                pushIndex = i;
            }
            if(col->contains(key))
            {
                delete col;
                return false;
            }
            delete col;
        }
        else
        {
            if(pushIndex == 0)
            {
                Collection col(name);
                col.push(this->key, this->value);
                col.writeToFile(part);
                return true;
            }
            else
            {
                std::filesystem::path part = collectionPath / (std::to_string(pushIndex) + ".json");
                Collection *col = nullptr;
                std::ifstream ifs(part);
                try
                {
                    checkNextChar(ifs, '{');
                    if(!readPartOfCollection(ifs, col, tuples_limit))
                    {
                        throw std::runtime_error("");
                    }
                    checkNextChar(ifs, '}');
                } catch(std::runtime_error &e)
                {
                    ifs.close();
                    delete col;
                    throw std::runtime_error("corrupted database " + std::string(e.what()));
                }
                ifs.close();
                if(col->push(this->key, this->value))
                {
                    col->writeToFile(part);
                    delete col;
                    return true;
                }
                else
                {
                    delete col;
                    return false;
                }
            }
            break;
        }
    }
    return false;
}

bool OperationDEL::execute(const std::filesystem::path &collectionPath, size_t tuples_limit) const
{
    for(size_t i = 1;; i++)
    {
        std::filesystem::path part = collectionPath / (std::to_string(i) + ".json");
        if(std::filesystem::exists(part))
        {
            if(!std::filesystem::is_regular_file(part))
            {
                throw std::runtime_error("corrupted database");
            }

            Collection *col = nullptr;
            std::ifstream ifs(part);
            try
            {
                checkNextChar(ifs, '{');
                if(!readPartOfCollection(ifs, col, tuples_limit))
                {
                    throw std::runtime_error("");
                }
                checkNextChar(ifs, '}');
            } catch(std::runtime_error &e)
            {
                delete col;
                throw std::runtime_error("corrupted database " + std::string(e.what()));
            }
            if(col->contains(this->key))
            {
                if(col->remove(this->key))
                {
                    col->writeToFile(part);
                    delete col;
                    return true;
                }
                else
                {
                    delete col;
                    break;
                }
            }
            delete col;
        }
        else
        {
            break;
        }
    }
    return false;
}

Operation* Operation::getOperation(std::istream &ifs)
{
    Operation *op = nullptr;
    checkNextChar(ifs, '{');
    std::string str = readString(ifs);
    checkNextChar(ifs, ':');
    try
    {
        if(str == "$inc")
        {
            op = new OperationINC(ifs);
        }
        else if(str == "$push")
        {
            op = new OperationPUSH(ifs);
        }
        else if(str == "$del")
        {
            op = new OperationDEL(ifs);
        }
        else if(str == "$set")
        {
            op = new OperationSET(ifs);
        }
        else
        {
            throw std::runtime_error("unknown operation " + str);
        }
        checkNextChar(ifs, '}');
    } catch(...)
    {
        delete op;
        throw;
    }
    return op;
}