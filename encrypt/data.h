#pragma once
namespace encrypt {
    class data {
        int length;
        unsigned char* d;
        public:
        const int getLength() const;
        const unsigned char* getData() const;
        data(int length);
        data(int length, unsigned char* d);
        data(const data& other);
        data(data&& other);
        ~data();
        data& operator=(const data& other);
        data& operator=(data&& other);
        data operator+(const data& b);
        data& operator+=(const data& b);
    };
}