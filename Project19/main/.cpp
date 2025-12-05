#include <iostream>
#include <cstring>

class MyString {
private:
    char* str;
    int length;
    static int objectCount;

    void initEmpty(int size = 80) {
        length = size;
        str = new char[length + 1];
        for (int i = 0; i < length; ++i)
            str[i] = '\0';
        str[length] = '\0';
    }

public:

    MyString() {
        initEmpty(80);
        ++objectCount;
    }


    MyString(int size) {
        initEmpty(size);
        ++objectCount;
    }


    MyString(const char* s) {
        length = std::strlen(s);
        str = new char[length + 1];
        std::strcpy(str, s);
        ++objectCount;
    }

    MyString(const MyString& other) {
        length = other.length;
        str = new char[length + 1];
        std::strcpy(str, other.str);
        ++objectCount;
    }


    ~MyString() {
        delete[] str;
        --objectCount;
    }

    static int getObjectCount() {
        return objectCount;
    }


    MyString& operator=(const MyString& other) {
        if (this == &other) return *this;
        delete[] str;
        length = other.length;
        str = new char[length + 1];
        std::strcpy(str, other.str);
        return *this;
    }


    void input() {
        char buffer[1024];
        std::cout << "Введите строку: ";
        std::cin.getline(buffer, 1024);
        delete[] str;
        length = std::strlen(buffer);
        str = new char[length + 1];
        std::strcpy(str, buffer);
    }


    void print() const {
        std::cout << str << std::endl;
    }

    int MyStrLen() const {
        return length;
    }


    void MyStrcpy(const MyString& obj) {
        delete[] str;
        length = obj.length;
        str = new char[length + 1];
        std::strcpy(str, obj.str);
    }

    bool MyStrStr(const char* substr) const {
        return (std::strstr(str, substr) != nullptr);
    }


    int MyChr(char c) const {
        for (int i = 0; i < length; ++i) {
            if (str[i] == c) return i;
        }
        return -1;
    }
    void MyStrCat(const MyString& b) {
        char* newStr = new char[length + b.length + 1];
        std::strcpy(newStr, str);
        std::strcat(newStr, b.str);
        delete[] str;
        str = newStr;
        length += b.length;
    }

    void MyDelChr(char c) {
        char* newStr = new char[length + 1];
        int newLen = 0;
        for (int i = 0; i < length; ++i) {
            if (str[i] != c) {
                newStr[newLen++] = str[i];
            }
        }
        newStr[newLen] = '\0';
        delete[] str;
        str = newStr;
        length = newLen;
    }

    int MyStrCmp(const MyString& b) const {
        int cmp = std::strcmp(str, b.str);
        if (cmp < 0) return -1;
        else if (cmp > 0) return 1;
        else return 0;
    }

    char& operator[](int index) {
        if (index < 0 || index >= length) {
            throw std::out_of_range("Индекс вне диапазона");
        }
        return str[index];
    }

    const char& operator[](int index) const {
        if (index < 0 || index >= length) {
            throw std::out_of_range("Индекс вне диапазона");
        }
        return str[index];
    }
    void operator()() {
        input();
    }

    MyString operator+(char c) const {
        MyString result(length + 1);
        std::strcpy(result.str, str);
        result.str[length] = c;
        result.str[length + 1] = '\0';
        result.length = length + 1;
        return result;
    }
    friend MyString operator+(char c, const MyString& obj) {
        MyString result(obj.length + 1);
        result.str[0] = c;
        std::strcpy(result.str + 1, obj.str);
        result.length = obj.length + 1;
        return result;
    }

    MyString operator+(int n) const {
        MyString result(length + n);
        std::strcpy(result.str, str);
        for (int i = length; i < length + n; ++i)
            result.str[i] = '\0';
        return result;
    }

    friend MyString operator+(int n, const MyString& obj) {
        MyString result(obj.length + n);
        std::strcpy(result.str, obj.str);
        for (int i = obj.length; i < obj.length + n; ++i)
            result.str[i] = '\0';
        return result;
    }

    MyString operator++(int) {
        MyString temp = *this;
        *this = *this + 'X';
        return temp;
    }

    MyString& operator++() {
        *this = 'Y' + *this;
        return *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const MyString& obj) {
        os << obj.str;
        return os;
    }

    friend std::istream& operator>>(std::istream& is, MyString& obj) {
        char buffer[1024];
        is.getline(buffer, 1024);
        obj.length = std::strlen(buffer);
        delete[] obj.str;
        obj.str = new char[obj.length + 1];
        std::strcpy(obj.str, buffer);
        return is;
    }
};

int MyString::objectCount = 0;
