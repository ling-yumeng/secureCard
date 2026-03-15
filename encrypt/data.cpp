#include "data.h"
#include <string.h>
namespace encrypt {
    const int data::getLength() const
    {
        return this->length;
    }
    const unsigned char* data::getData() const
    {
        return this->d;
    }
    data::data(int length)
    {
        this->length = length;
        this->d = new unsigned char[length];
    }
    data::data(int length, unsigned char* d)
    {
        this->length = length;
        this->d = new unsigned char[length];
        memcpy(this->d, d, length);
    }
    data::data(const data& other)
    {
        this->length = other.length;
        this->d = new unsigned char[other.length];
        memcpy(this->d, other.d, other.length);
    }
    data::data(data&& other)
    {
        this->length = other.length;
        this->d = other.d;
        other.d = nullptr;
    }
    data& data::operator=(const data& other)
    {
        this->length = other.length;
        delete[] this->d;
        this->d = new unsigned char[other.length];
        memcpy(this->d, other.d, other.length);
        return *this;
    }
    data& data::operator=(data&& other)
    {
        this->length = other.length;
        delete[] this->d;
        this->d = other.d;
        other.d = nullptr;
        return *this;
    }
    data::~data()
    {
        delete[] this->d;
        this->d = NULL;
        this->length = 0;
    }
    data data::operator+(const data& b)
    {
        auto buffer = new unsigned char[this->length + b.length];
        memcpy(buffer, this->d, this->length);
        memcpy(buffer+this->length, b.d, b.length);
        data retv(this->length + b.length, buffer);
        delete[] buffer;
        return retv;
    }
    data& data::operator+=(const data& b)
    {
        auto old_d = this->d;
        this->d = new unsigned char[this->length + b.length];
        memcpy(this->d, old_d, this->length);
        memcpy(this->d+this->length, b.d, b.length);
        delete[] old_d;
        this->length += b.length;
        return *this;
    }
}