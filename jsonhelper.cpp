#include "jsonhelper.h"

void skipSpaces(std::istream &ifs)
{
    while(isspace(ifs.peek()))
    {
        ifs.get();
    }
}

int readInt(std::istream &ifs)
{
    skipSpaces(ifs);
    std::string num = "";
    char c;
    do
    {
        c = ifs.peek();
        if(c == '-')
        {
            if(num == "")
            {
                num += c;
            }
            else
            {
                throw std::runtime_error("bad json int");
            }
        }
        else if(isspace(c) || c == ',' || c == '}' || c == ']')
        {
            return std::stoi(num);
        }
        else if(c < '0' || c > '9')
        {
            throw std::runtime_error("bad json int");
        }
        else
        {
            num += c;
        }
    } while(ifs.get());
    return std::stoi(num);
}

std::string readString(std::istream &ifs)
{
    skipSpaces(ifs);
    char c;
    ifs.get(c);
    if(c != '\"')
    {
        throw std::runtime_error("bad json string");
    }
    std::string str;
    while(ifs.get(c))
    {
        if(c == '\"')
        {
            return str;
        }
        else if(c == EOF)
        {
            throw std::runtime_error("bad json string");
        }
        else
        {
            str += c;
        }
    }
    return str;
}

char nextChar(std::istream &ifs)
{
    skipSpaces(ifs);
    char c;
    ifs.get(c);
    return c;
}

char nextCharPeek(std::istream &ifs)
{
    skipSpaces(ifs);
    return ifs.peek();
}

std::variant<int, std::string> readVariant(std::istream &ifs)
{
    char nc = nextCharPeek(ifs);
    if(nc == '\"')
    {
        return readString(ifs);
    }
    else if(nc == '-' || (nc >= '0' && nc <= '9'))
    {
        return readInt(ifs);
    }
    else
    {
        throw std::runtime_error("unknown json variant");
    }
}

void checkNextChar(std::istream &ifs, char expected)
{
    char c = nextChar(ifs);
    if(c != expected)
    {
        throw std::runtime_error(std::string("expected ") + expected + " got " + c);
    }
}

void readVariantArray(std::istream &ifs, Array<std::variant<int, std::string>> &arr)
{
    checkNextChar(ifs, '[');
    while(nextCharPeek(ifs) != ']')
    {
        arr.add(readVariant(ifs));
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
}

void readStringArray(std::istream &ifs, Array<std::string> &arr)
{
    checkNextChar(ifs, '[');
    while(nextCharPeek(ifs) != ']')
    {
        arr.add(readString(ifs));
        char nc = nextChar(ifs);
        if(nc == ']')
        {
            break;
        }
        else if(nc != ',')
        {
            throw std::runtime_error("bad json string array");
        }
    }
}