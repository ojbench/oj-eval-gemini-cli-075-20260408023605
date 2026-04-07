#ifndef STR_HPP
#define STR_HPP

#include <algorithm>
#include <cstring>
#include <vector>

class str
{
private:
    char *data;
    size_t length;

public:
    str() {
        length = 0;
        data = new char[1];
        data[0] = '\0';
    }

    str(const char &c) {
        length = 1;
        data = new char[2];
        data[0] = c;
        data[1] = '\0';
    }

    str(const char *&& s_) {
        if (s_) {
            length = std::strlen(s_);
            data = new char[length + 1];
            std::strcpy(data, s_);
        } else {
            length = 0;
            data = new char[1];
            data[0] = '\0';
        }
    }

    str &operator=(const char *&& s_) {
        if (data) {
            delete[] data;
        }
        if (s_) {
            length = std::strlen(s_);
            data = new char[length + 1];
            std::strcpy(data, s_);
        } else {
            length = 0;
            data = new char[1];
            data[0] = '\0';
        }
        return *this;
    }

    str(const str &other) {
        length = other.length;
        data = new char[length + 1];
        std::strcpy(data, other.data);
    }

    str &operator=(const str &other) {
        if (this != &other) {
            delete[] data;
            length = other.length;
            data = new char[length + 1];
            std::strcpy(data, other.data);
        }
        return *this;
    }

    char &operator[](size_t pos) {
        return data[pos];
    }

    size_t len() const {
        return length;
    }

    str join(const std::vector<str> &strs) const {
        if (strs.empty()) return str();
        size_t total_len = 0;
        for (size_t i = 0; i < strs.size(); ++i) {
            total_len += strs[i].len();
        }
        total_len += length * (strs.size() - 1);
        
        str res;
        delete[] res.data;
        res.length = total_len;
        res.data = new char[total_len + 1];
        
        size_t current_pos = 0;
        for (size_t i = 0; i < strs.size(); ++i) {
            std::memcpy(res.data + current_pos, strs[i].data, strs[i].len());
            current_pos += strs[i].len();
            if (i + 1 < strs.size()) {
                std::memcpy(res.data + current_pos, data, length);
                current_pos += length;
            }
        }
        res.data[total_len] = '\0';
        return res;
    }

    str slice(size_t l, size_t r) const {
        if (l >= r || l >= length) return str();
        if (r > length) r = length;
        str res;
        delete[] res.data;
        res.length = r - l;
        res.data = new char[res.length + 1];
        std::memcpy(res.data, data + l, res.length);
        res.data[res.length] = '\0';
        return res;
    }

    ~str() {
        delete[] data;
    }
};

#endif
