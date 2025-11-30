#include "database.h"

Database::Database(const std::string &name, const size_t tuples_limit, const std::filesystem::path &path)
: path(path / name), tuples_limit(tuples_limit), collections(Array<std::string>()), name(name)
{
    if(std::filesystem::exists(this->path))
    {
        std::filesystem::remove_all(this->path);
    }
    std::filesystem::create_directory(this->path);
    generateInfoFile();
}

bool Database::readWriteCollections(std::istream &ifs)
{
    bool mainResult = false;
    checkNextChar(ifs, '{');
    //read collections
    while(1)
    {
        Collection *col = nullptr;
        
        bool result = readPartOfCollection(ifs, col, this->tuples_limit);
        if(this->collections.contains(col->getName()))
        {
            while(!result)
            {
                result = readPartOfCollection(ifs, col, this->tuples_limit);
            }
        }
        else
        {
            std::filesystem::path collectionPath = this->path / col->getName();
            
            if(std::filesystem::exists(collectionPath))
            {
                std::filesystem::remove_all(collectionPath);
            }
            std::filesystem::create_directory(collectionPath);
            col->writeToFile(collectionPath / "1.json");

            //read all parts
            for(int i = 2; !result; i++)
            {
                result = readPartOfCollection(ifs, col, this->tuples_limit);
                //write to file
                col->writeToFile(collectionPath / (std::to_string(i) + ".json"));
            }
            this->collections.add(col->getName());
            mainResult = true;
        }
        delete col;

        char nc = nextChar(ifs);
        if(nc == '}')
        {
            break;
        }
        else if(nc != ',')
        {
            throw std::runtime_error("bad collection json");   
        }
    }
    return mainResult;
}

Database::Database(const std::filesystem::path &path) : tuples_limit(0), collections(Array<std::string>()), name("")
{
    if(std::filesystem::is_directory(path))
    {
        this->path = path;
        std::ifstream ifs(path / "info.json");
        if(!ifs.is_open())
        {
            throw std::runtime_error("info.json corrupted");
        }
        try
        {
            checkNextChar(ifs, '{');
            if(readString(ifs) != "tuples_limit")
            {
                throw std::runtime_error("bad info.json format");
            }
            checkNextChar(ifs, ':');
            this->tuples_limit = readInt(ifs);
            checkNextChar(ifs, ',');
            if(readString(ifs) != "collections")
            {
                throw std::runtime_error("bad info.json format");
            }
            checkNextChar(ifs, ':');
            readStringArray(ifs, this->collections);
            checkNextChar(ifs, '}');
            ifs.close();
            generateInfoFile();
            return;
        } catch(const std::runtime_error &e)
        {
            ifs.close();
            throw std::runtime_error("info.json corrupted" + std::string(e.what()));
        }
    }
    else if(!std::filesystem::is_regular_file(path))
    {
        throw std::runtime_error("unknown input path");
    }
    std::ifstream ifs(path);
    if(!ifs.is_open())
    {
        throw std::runtime_error("cant open file");
    }
    checkNextChar(ifs, '{');
    std::string tag;
    int checkedTags = 0;
    while(ifs)
    {
        tag = readString(ifs);
        checkNextChar(ifs, ':');
        if(tag == "name")
        {
            this->name = readString(ifs);
        }
        else if(tag == "tuples_limit")
        {
            this->tuples_limit = readInt(ifs);
        }
        else if(tag == "structure")
        {
            if(name == "" || tuples_limit == 0)
            {
                throw std::runtime_error("unexpected tag " + tag);
            }
            this->path = std::filesystem::absolute(path).parent_path() / this->name;
            if(std::filesystem::exists(this->path))
            {
                std::filesystem::remove_all(this->path);
            }
            std::filesystem::create_directory(this->path);

            readWriteCollections(ifs);
            
        }
        else
        {
            throw std::runtime_error("unexpected tag " + tag);
        }

        checkedTags++;
        char nc = nextChar(ifs);
        if(nc == '}')
        {
            break;
        }
        else if(nc != ',')
        {
            throw std::runtime_error("bad database json");   
        }
    }

    if(checkedTags != 3)
    {
        throw std::runtime_error("bad database json");
    }
    
    ifs.close();
    generateInfoFile();
}

bool Database::checkCondition(const std::filesystem::path &collectionPath, Condition &cond) const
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
            checkNextChar(ifs, '{');
            if(!readPartOfCollection(ifs, col, this->tuples_limit))
            {
                ifs.close();
                throw std::runtime_error("corrupted database");
            }
            checkNextChar(ifs, '}');
            ifs.close();
            if((cond.check(*col) == ConditionState::TRUE))
            {
                return true;
            }
        }
        else
        {
            break;
        }
    }
    return false;
}

void Database::printCollection(const std::filesystem::path &collection, const Array<std::string> &projection) const
{
    for(size_t i = 1;; i++)
    {
        std::filesystem::path part = collection / (std::to_string(i) + ".json");
        if(std::filesystem::exists(part))
        {
            if(!std::filesystem::is_regular_file(part))
            {
                throw std::runtime_error("corrupted database");
            }
            Collection *col = nullptr;
            std::ifstream ifs(part);
            checkNextChar(ifs, '{');
            if(!readPartOfCollection(ifs, col, this->tuples_limit))
            {
                ifs.close();
                throw std::runtime_error("corrupted database");
            }
            checkNextChar(ifs, '}');
            ifs.close();
            if(i == 1)
            {
                std::cout << col->getName() << "\n";
            }
            if(projection.getSize() == 0)
            {
                col->print();
            }
            else
            {
                for(size_t i = 0; i < projection.getSize(); i++)
                {
                    std::variant<int, std::string> *var = col->get(projection.get(i));
                    if(var != nullptr)
                    {
                        std::cout << "\"" << projection.get(i) << "\": ";
                        if (std::holds_alternative<int>(*var))
                        {
                            const int *value = std::get_if<int>(var);
                            std::cout << *value;
                        }
                        else if(std::holds_alternative<std::string>(*var))
                        {
                            const std::string *value = std::get_if<std::string>(var);
                            std::cout << "\"" << *value << "\"";
                        }
                        std::cout << "\n";
                    }
                }
            }
        }
        else
        {
            break;
        }
    }
}

bool Database::find(const std::string &condition, const std::string &projection, const size_t amount) const
{
    bool found = false;
    Condition *cond;
    try
    {
        std::istringstream condStream(condition);
        cond = Condition::getCondition(condStream);
    } catch(const std::runtime_error &e)
    {
        throw std::runtime_error("bad condition: " + std::string(e.what()));
    }
    Array<std::string> proj;
    try
    {
        std::istringstream projStream(projection);
        readStringArray(projStream, proj);
    } catch(const std::runtime_error &e)
    {
        throw std::runtime_error("bad projection: " + std::string(e.what()));
    }
    size_t count = 0;
    for (size_t i = 0; i < this->collections.getSize(); i++)
    {
        std::filesystem::path collectionPath = this->path / this->collections.get(i);
        if (std::filesystem::is_directory(collectionPath))
        {
            if(checkCondition(collectionPath, *cond))
            {
                count++;
                found = true;
                printCollection(collectionPath, proj);
                if(count == amount)
                {
                    break;
                }
            }
            cond->reset();
        }
    }
    delete cond;
    return found;
}

bool Database::find_one(const std::string &condition, const std::string &projection) const
{
    return find(condition, projection, 1);
}

bool Database::find_many(const std::string &condition, const std::string &projection) const
{
    return find(condition, projection, 0);
}

bool Database::insert(const std::string &collection)
{
    std::istringstream colStream(collection);
    bool inserted = false;
    try
    {
        inserted = readWriteCollections(colStream);
    } catch(const std::runtime_error &e)
    {
        throw std::runtime_error("bad collection: " + std::string(e.what()));
    }
    if(inserted)
    {
        generateInfoFile();
    }
    return inserted;
}

bool Database::update(const std::string &condition, const std::string &request, const size_t amount)
{
    bool updated = false;
    Condition *cond = nullptr;
    try
    {
        std::istringstream condStream(condition);
        cond = Condition::getCondition(condStream);
    } catch(const std::runtime_error &e)
    {
        throw std::runtime_error("bad condition: " + std::string(e.what()));
    }
    Operation *op = nullptr;
    try
    {
        std::istringstream opStream(request);
        op = Operation::getOperation(opStream);
    } catch(const std::runtime_error &e)
    {
        delete cond;
        throw std::runtime_error("bad operation: " + std::string(e.what()));
    }
    size_t count = 0;
    for (size_t i = 0; i < this->collections.getSize(); i++)
    {
        std::filesystem::path collectionPath = this->path / this->collections.get(i);
        if (std::filesystem::is_directory(collectionPath))
        {
            if(checkCondition(collectionPath, *cond))
            {
                try
                {
                    if(op->execute(collectionPath, this->tuples_limit))
                    {
                        updated = true;
                        count++;
                        if(count == amount)
                        {
                            break;
                        }
                    }
                } catch(...)
                {
                    delete cond;
                    delete op;
                    throw;
                }
            }
            cond->reset();
        }
        else
        {
            delete cond;
            delete op;
            throw std::runtime_error("corrupted database");
        }
    }
    delete cond;
    delete op;
    return updated;
}

bool Database::update_one(const std::string &condition, const std::string &request)
{
    return update(condition, request, 1);
}

bool Database::update_many(const std::string &condition, const std::string &request)
{
    return update(condition, request, 0);
}

bool Database::remove(const std::string &condition, const size_t amount)
{
    bool removed = false;
    Condition *cond;
    try
    {
        std::istringstream condStream(condition);
        cond = Condition::getCondition(condStream);
    } catch(const std::runtime_error &e)
    {
        throw std::runtime_error("bad condition: " + std::string(e.what()));
    }
    size_t count = 0;
    for (size_t i = 0; i < this->collections.getSize(); i++)
    {
        std::filesystem::path collectionPath = this->path / this->collections.get(i);
        if (std::filesystem::is_directory(collectionPath))
        {
            if(checkCondition(collectionPath, *cond))
            {
                count++;
                removed = true;
                std::filesystem::remove_all(collectionPath);
                this->collections.remove(i);
                i--;
                if(count == amount)
                {
                    break;
                }
            }
            cond->reset();
        }
    }
    delete cond;
    if(removed)
    {
        generateInfoFile();
    }
    return removed;
}

bool Database::remove_one(const std::string &condition)
{
    return remove(condition, 1);
}

bool Database::remove_many(const std::string &condition)
{
    return remove(condition, 0);
}

void Database::saveToFile(const std::string &file) const
{
    std::ofstream ofs(file);
    if(!ofs.is_open())
    {
        throw std::runtime_error("cant open file");
    }

    ofs << "{\n";
    ofs << "\"name\": \"" << this->name << "\",\n",
    ofs << "\"tuples_limit\": " << this->tuples_limit << ",\n";
    ofs << "\"structure\": {\n";
    for(size_t i = 0; i < this->collections.getSize(); i++)
    {
        std::filesystem::path collectionPath = this->path / this->collections.get(i);
    }
    ofs << "}";
    ofs.close();
}

void Database::generateInfoFile()
{
    std::ofstream ofs(this->path / "info.json");
    ofs << "{\"tuples_limit\": " << this->tuples_limit << ", \"collections\": [";
    for(size_t i = 0; i < this->collections.getSize(); i++)
    {
        ofs << "\"" << this->collections.get(i) << "\"";
        if(i < this->collections.getSize()-1)
        {
            ofs << ",";
        }
    }
    ofs << "]}";
    ofs.close();
}