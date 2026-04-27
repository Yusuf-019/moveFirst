#pragma once
#include <cassert>
using namespace std;

class myString {
private:
    size_t _length = 0;
    size_t _capacity = 16;
    char* _text = nullptr;

    void setText(const char* text) {


        _length = strlen(text);
        _capacity = _length + 1;

        _text = new char[_capacity];

        for (size_t i = 0; i < _length; i++) {
            _text[i] = text[i];
        }
        _text[_length] = '\0';
    }

public:
    myString() {
        _text = new char[_capacity];
        _text[0] = '\0';
    }

    myString(const char* text) {
        setText(text);
    }

    myString(const myString& other) {
        _length = other._length;
        _capacity = other._capacity;

        _text = new char[_capacity];

        for (size_t i = 0; i < _length; i++) {
            _text[i] = other._text[i];
        }
        _text[_length] = '\0';
    }

    ~myString() {
        delete[] _text;
    }

    myString& operator=(const myString& other) {
        if (this == &other) 
            return *this;

        delete[] _text;

        _length = other._length;
        _capacity = other._capacity;

        _text = new char[_capacity];

        for (size_t i = 0; i < _length; i++) {
            _text[i] = other._text[i];
        }
        _text[_length] = '\0';

        return *this;
    }

    char& front() {
        assert(_length > 0);
        return _text[0];
    }

    char& back() {
        assert(_length > 0);
        return _text[_length - 1];
    }

    char& at(size_t index) {
        assert(index < _length);
        return _text[index];
    }

    size_t size() const {
        return _length;
    }

    size_t capacity() const {
        return _capacity;
    }

    bool empty() const {
        return _length == 0;
    }

    void clear() {
        _length = 0;
        _text[0] = '\0';
    }

    size_t find(char chr) const {
        for (size_t i = 0; i < _length; i++) {
            if (_text[i] == chr) 
                return i;
        }
        return _length;
    }

    size_t rfind(char chr) const {
        for (int i = (int)_length - 1; i >= 0; i--) {
            if (_text[i] == chr) 
                return i;
        }
        return _length;
    }

    void reserve(size_t newCapacity) {
        if (newCapacity <= _capacity) 
            return;

        char* newText = new char[newCapacity];

        for (size_t i = 0; i < _length; i++) {
            newText[i] = _text[i];
        }

        newText[_length] = '\0';

        delete[] _text;
        _text = newText;
        _capacity = newCapacity;
    }

    void resize(size_t newSize) {
        if (newSize + 1 > _capacity) {
            reserve(newSize + 1);
        }

        _length = newSize;
        _text[_length] = '\0';
    }

    void shrink_to_fit() {
        char* newText = new char[_length + 1];

        for (size_t i = 0; i < _length; i++) {
            newText[i] = _text[i];
        }
        newText[_length] = '\0';

        delete[] _text;
        _text = newText;
        _capacity = _length + 1;
    }

    myString append(const char* text) {
        size_t addLen = strlen(text);
        size_t newLen = _length + addLen;

        if (newLen + 1 > _capacity) {
            reserve(newLen + 1);
        }

        for (size_t i = 0; i < addLen; i++) {
            _text[_length + i] = text[i];
        }

        _length = newLen;
        _text[_length] = '\0';

        return *this;
    }

    int compare(const myString right) {
        size_t minLen = (_length < right._length) ? _length : right._length;

        for (size_t i = 0; i < minLen; i++) {
            if (_text[i] < right._text[i]) 
                return -1;
            if (_text[i] > right._text[i]) 
                return 1;
        }

        if (_length < right._length) 
            return -1;
        if (_length > right._length) 
            return 1;

        return 0;
    }

    const char* print() const {
        return _text;
    }
};