#include "collection.h"

Collection::Node::Node(const std::string &key, const std::variant<int, std::string> &value)
: next(nullptr), key(key), value(value) {};

void Collection::initializeChains()
{
    if(this->capacity == 0)
    {
        this->capacity = 1;
    }
    this->chains = new Node*[this->capacity];
    for(size_t i = 0; i < this->capacity; i++)
    {
        this->chains[i] = nullptr;
    }
}

void Collection::deleteChains(Node **chains, const size_t chainsSize)
{
    for(size_t i = 0; i < chainsSize; i++)
    {
        Node *node = chains[i];
        if(node != nullptr)
        {
            Node *toDelete = node;
            node = node->next;
            delete toDelete;
        }
    }
    delete[] chains;
}

void Collection::destruct()
{
    deleteChains(this->chains, this->capacity);
}

size_t Collection::hash(const std::string &key) const
{
    return std::hash<std::string>{}(key) % capacity;
}

Collection::~Collection()
{
    destruct();
}

void Collection::resize()
{
    Node **oldChains = this->chains;
    size_t oldCapacity = this->capacity;
    this->capacity *= 2;
    this->chains = new Node*[this->capacity];
    initializeChains();
    this->size = 0;
    for(size_t i = 0; i < oldCapacity; i++)
    {
        Node *node = oldChains[i];
        while(node != nullptr)
        {
            pushNoCheck(node->key, node->value);
            node = node->next;
        }
    }

    deleteChains(oldChains, oldCapacity);
}

void Collection::readNodes(std::istream &ifs)
{
    if(nextChar(ifs) != '{')
    {
        throw std::runtime_error("bad json collection");
    }
    while(ifs)
    {
        std::string key = readString(ifs);
        if(nextChar(ifs) != ':')
        {
            throw std::runtime_error("bad json collection");
        }
        push(key, readVariant(ifs));
        
        char c = nextChar(ifs);
        if(c == '}')
        {
            break;
        }
        else if(c != ',')
        {
            throw std::runtime_error("bad json collection");
        }
    }
}

Collection::Collection(const std::string &name, const size_t capacity) : chains(nullptr), name(name), size(0), capacity(capacity)
{
    initializeChains();
}

bool Collection::pushNoCheck(const std::string &key, const std::variant<int, std::string> &value)
{
    size_t h = hash(key);
    Node *newNode = new Node(key, value);
    if(this->chains[h] != nullptr)
    {
        newNode->next = this->chains[h];
    }

    this->chains[h] = newNode;
    this->size++;
    return true;
}

bool Collection::push(const std::string &key, const std::variant<int, std::string> &value)
{
    if(contains(key))
    {
        return false;
    }
    if((double)(this->size+1) / (double)this->capacity > MAX_LOAD)
    {
        resize();
    }
    
    return pushNoCheck(key, value);
}

bool Collection::increment(const std::string &key, const std::variant<int, std::string> &value)
{
    size_t h = hash(key);
    Node *node = this->chains[h];
    while(node != nullptr)
    {
        if(node->key == key)
        {
            if(node->value.index() == value.index())
            {
                if (std::holds_alternative<int>(node->value))
                {
                    int *a = std::get_if<int>(&(node->value));
                    const int *b = std::get_if<int>(&(value));
                    *a += *b;
                }
                else if(std::holds_alternative<std::string>(node->value))
                {
                    std::string *a = std::get_if<std::string>(&(node->value));
                    const std::string *b = std::get_if<std::string>(&(value));
                    *a += *b;
                }
                else
                {
                    throw std::runtime_error("unknown variant");
                }
            }
            return true;
        }
        node = node->next;
    }
    return false;
}

bool Collection::set(const std::string &key, const std::variant<int, std::string> &value)
{
    size_t h = hash(key);
    Node *node = this->chains[h];
    while(node != nullptr)
    {
        if(node->key == key)
        {
            node->value = value;
            return true;
        }
        node = node->next;
    }
    return false;
}

bool Collection::remove(const std::string &key)
{
    size_t h = hash(key);
    Node *node = this->chains[h];
    if(node->key == key)
    {
        this->chains[h] = node->next;
        delete node;
        this->size--;
        return true;
    }

    while(node->next != nullptr)
    {
        if(node->next->key == key)
        {
            Node *toDelete = node->next;
            node->next = node->next->next;
            delete toDelete;
            this->size--;
            return true;
        }
        node = node->next;
    }
    return false;
}

std::variant<int, std::string> *Collection::get(const std::string &key) const
{
    size_t h = hash(key);
    Node *node = this->chains[h];
    while(node != nullptr)
    {
        if(node->key == key)
        {
            return &node->value;
        }
        node = node->next;
    }
    return nullptr;
}

bool Collection::contains(const std::string &key) const
{
    return get(key) != nullptr;
}

void Collection::clear()
{
    destruct();
    this->chains = new Node*[1];
    this->capacity = 1;
    this->size = 0;
    initializeChains();
}

std::string Collection::getName() const
{
    return this->name;
}

int Collection::getSize() const
{
    return this->size;
}

void Collection::writeToFile(const std::filesystem::path &file) const
{
    std::ofstream ofs(file);
    if(!ofs.is_open())
    {
        throw std::runtime_error("cant open file " + file.string());
    }

    ofs << "{ \"" << this->name << "\": {\n";
    size_t writeSize = 0;
    for(size_t i = 0; i < this->capacity; i++)
    {
        Node *node = this->chains[i];
        while(node != nullptr)
        {
            ofs << "\"" << node->key << "\": ";
            if (std::holds_alternative<int>(node->value))
            {
                const int *value = std::get_if<int>(&(node->value));
                ofs << *value;
            }
            else if(std::holds_alternative<std::string>(node->value))
            {
                const std::string *value = std::get_if<std::string>(&(node->value));
                ofs << "\"" << *value << "\"";
            }
            node = node->next;
            if(writeSize < this->size - 1)
            {
                ofs << ",";
            }
            writeSize++;
            ofs << "\n";
        }
    }
    ofs << "}}";
    ofs.close();
}

void Collection::print() const
{
    for(size_t i = 0; i < this->capacity; i++)
    {
        Node *node = this->chains[i];
        while(node != nullptr)
        {
            std::cout << "\"" << node->key << "\": ";
            if (std::holds_alternative<int>(node->value))
            {
                const int *value = std::get_if<int>(&(node->value));
                std::cout << *value;
            }
            else if(std::holds_alternative<std::string>(node->value))
            {
                const std::string *value = std::get_if<std::string>(&(node->value));
                std::cout << "\"" << *value << "\"";
            }
            std::cout << "\n";
            node = node->next;
        }
    }
}

//return if reached end of collection 
bool readPartOfCollection(std::istream &ifs, Collection *&col, const size_t fieldAmount)
{
    if(col != nullptr)
    {
        col->clear();
    }
    else
    {
        col = new Collection(readString(ifs), fieldAmount);
        checkNextChar(ifs, ':');
        checkNextChar(ifs, '{');
    }
    for(size_t i = 0; i < fieldAmount; i++)
    {
        if(nextCharPeek(ifs) == '}')
        {
            nextChar(ifs);
            return true;
        }
        std::string key = readString(ifs);
        checkNextChar(ifs, ':');
        char nc = nextCharPeek(ifs);
        col->push(key, readVariant(ifs));
        nc = nextChar(ifs);
        if(nc == '}')
        {
            return true;
        }
        else if(nc != ',')
        {
            throw std::runtime_error("bad json");
        }
    }
    return false;
}