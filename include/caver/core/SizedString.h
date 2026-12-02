#ifndef CAVER_SIZEDSTRING_H
#define CAVER_SIZEDSTRING_H

#include <string>
#include <cstddef>

namespace Caver {

#if defined(CAVER_EXPT)
struct SizedString {
    std::string* ptr;
    char _pad[16];

    SizedString() : ptr(new std::string()) {}
    explicit SizedString(const std::string& str) : ptr(new std::string(str)) {}
    SizedString(const char* str) : ptr(new std::string(str ? str : "")) {}
    SizedString(const SizedString& o) : ptr(new std::string(*o.ptr)) {}
    SizedString(SizedString&& o) noexcept : ptr(o.ptr) { o.ptr = new std::string(); }
    ~SizedString() { delete ptr; }

    SizedString& operator=(const SizedString& o) {
        if (this != &o) *ptr = *o.ptr;
        return *this;
    }
    SizedString& operator=(const std::string& str) {
        *ptr = str;
        return *this;
    }
    SizedString& operator=(const char* str) {
        *ptr = str ? str : "";
        return *this;
    }
    SizedString& operator=(SizedString&& o) noexcept {
        if (this != &o) {
            delete ptr;
            ptr = o.ptr;
            o.ptr = new std::string();
        }
        return *this;
    }

    operator std::string&() { return *ptr; }
    operator const std::string&() const { return *ptr; }
    const std::string& str() const { return *ptr; }
    std::string& str() { return *ptr; }

    bool empty() const { return ptr->empty(); }
    size_t size() const { return ptr->size(); }
    size_t length() const { return ptr->length(); }
    const char* c_str() const { return ptr->c_str(); }
    const char* data() const { return ptr->data(); }
    char* data() { return &(*ptr)[0]; }
    void clear() { ptr->clear(); }
    SizedString& assign(const std::string& str) { *ptr = str; return *this; }
    SizedString& assign(const char* s) { *ptr = (s ? s : ""); return *this; }

    size_t find(const std::string& str, size_t pos = 0) const { return ptr->find(str, pos); }
    size_t find(const char* s, size_t pos = 0) const { return ptr->find(s, pos); }
    size_t rfind(const std::string& str, size_t pos = std::string::npos) const { return ptr->rfind(str, pos); }
    size_t rfind(const char* s, size_t pos = std::string::npos) const { return ptr->rfind(s, pos); }
    std::string substr(size_t pos = 0, size_t len = std::string::npos) const { return ptr->substr(pos, len); }

    bool operator==(const std::string& o) const { return *ptr == o; }
    bool operator==(const char* o) const { return *ptr == o; }
    bool operator==(const SizedString& o) const { return *ptr == *o.ptr; }
    bool operator!=(const std::string& o) const { return *ptr != o; }
    bool operator!=(const char* o) const { return *ptr != o; }
    bool operator!=(const SizedString& o) const { return *ptr != *o.ptr; }
    bool operator<(const SizedString& o) const { return *ptr < *o.ptr; }
    bool operator<(const std::string& o) const { return *ptr < o; }
    std::string operator+(const std::string& o) const { return *ptr + o; }
    std::string operator+(const char* o) const { return *ptr + o; }
    std::string operator+(char c) const { return *ptr + c; }
    SizedString& operator+=(const std::string& o) { *ptr += o; return *this; }
    SizedString& operator+=(const char* o) { *ptr += o; return *this; }
    SizedString& operator+=(char c) { *ptr += c; return *this; }
};

inline bool operator==(const std::string& a, const SizedString& b) { return a == b.str(); }
inline bool operator!=(const std::string& a, const SizedString& b) { return a != b.str(); }
inline std::string operator+(const std::string& a, const SizedString& b) { return a + b.str(); }

static_assert(sizeof(SizedString) == 24, "sizeof(SizedString) must be 24");
#endif

} // namespace Caver

#endif // CAVER_SIZEDSTRING_H
