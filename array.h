#pragma once

#include <stdexcept>

template <typename T>
class Array
{
private:
    size_t size;

    size_t memorySize;
    
    T *memory;

    void resize()
    {
        T *oldMemory = this->memory;
        this->memorySize = size * 2 + (size == 0);
        this->memory = new T[this->memorySize];
        for(size_t i = 0; i < this->size; i++)
        {
            this->memory[i] = oldMemory[i];
        }
        delete[] oldMemory;
    }

public:
    Array() : size(0), memorySize(0), memory(nullptr) {};

    ~Array()
    {
        delete[] this->memory;
    }

    void add(const T &key)
    {
        if(this->memorySize < this->size + 1)
        {
            resize();
        }
        this->memory[size] = key;
        this->size++;
    }

    void remove(const size_t index)
    {
        if(index >= this->size)
        {
            return;
        }
        for(size_t i = index; i < size-1; i++)
        {
            swap(this->memory[i], this->memory[i+1]);
        }
        this->size--;
    }

    T &get(const size_t index) const
    {
        if(index >= size)
            throw std::out_of_range("");
        return memory[index];
    }

    size_t getSize() const
    {
        return this->size;
    }

    bool contains(const T &item)
    {
        for(size_t i = 0; i < this->size; i++)
        {
            if(this->memory[i] == item)
            {
                return true;
            }
        }
        return false;
    }
};