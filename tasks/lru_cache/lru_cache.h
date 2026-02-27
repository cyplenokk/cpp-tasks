#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <list>
#include <unordered_map>

class LRUCache {
public:
    explicit LRUCache(size_t capacity);

    size_t Size() const;
    size_t Capacity() const;

    void Clear() noexcept;

    std::optional<int> Get(const std::string& key);
    bool Put(const std::string& key, int value);
    bool Erase(const std::string& key);

    bool Pin(const std::string& key);
    bool Unpin(const std::string& key);

    void Merge(LRUCache& other);

private:
    size_t capacity_;
    struct Element {
        std::string key;
        int value;
        bool is_pom;
    };

    std::list<Element> elements_;
    using ListIterator = typename std::list<Element>::iterator;
    std::unordered_map<std::string, ListIterator> search_;
};
