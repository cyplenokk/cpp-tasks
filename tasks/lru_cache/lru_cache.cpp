#include "lru_cache.h"

// Your code goes here

LRUCache::LRUCache(size_t capacity) : capacity_(capacity) {
}

size_t LRUCache::Size() const {
    return elements_.size();
}

size_t LRUCache::Capacity() const {
    return capacity_;
}

void LRUCache::Clear() noexcept {
    elements_.clear();
    search_.clear();
}

std::optional<int> LRUCache::Get(const std::string& key) {
    auto it = search_.find(key);
    if (it != search_.end()) {
        ListIterator itetator_list_element = it->second;
        Element& elem = *itetator_list_element;
        if (!elem.is_pom) {
            elements_.splice(elements_.end(), elements_, itetator_list_element);
        }
        return elem.value;
    }
    return std::nullopt;
}

bool LRUCache::Put(const std::string& key, int value) {
    auto it = search_.find(key);
    if (it != search_.end()) {
        ListIterator itetator_list_element = it->second;
        Element& elem = *itetator_list_element;
        elem.value = value;
        if (!elem.is_pom) {
            elements_.splice(elements_.end(), elements_, itetator_list_element);
        }
        return false;
    }

    if (Size() >= Capacity()) {
        bool is_erase = false;
        for (auto it = elements_.begin(); it != elements_.end(); ++it) {
            if (!it->is_pom) {
                search_.erase(it->key);
                elements_.erase(it);
                is_erase = true;
                break;
            }
        }
        if (!is_erase) {
            return false;
        }
    }
    elements_.push_back({key, value, false});
    ListIterator new_iter = std::prev(elements_.end());
    search_[key] = new_iter;
    return true;
}

bool LRUCache::Erase(const std::string& key) {
    auto it = search_.find(key);
    if (it == search_.end()) {
        return false;
    }
    ListIterator itetator_list_element = it->second;
    search_.erase(it);
    elements_.erase(itetator_list_element);
    return true;
}

bool LRUCache::Pin(const std::string& key) {
    auto it = search_.find(key);
    if (it != search_.end()) {
        ListIterator itetator_list_element = it->second;
        if (itetator_list_element->is_pom) {
            return false;
        } else {
            itetator_list_element->is_pom = true;
            return true;
        }
    }
    return false;
}

bool LRUCache::Unpin(const std::string& key) {
    auto it = search_.find(key);
    if (it != search_.end()) {
        ListIterator itetator_list_element = it->second;
        if (!itetator_list_element->is_pom) {
            return false;
        } else {
            itetator_list_element->is_pom = false;
            elements_.splice(elements_.end(), elements_, itetator_list_element);
            return true;
        }
    }
    return false;
}

void LRUCache::Merge(LRUCache& other) {
    for (auto it = other.elements_.begin(); it != other.elements_.end();) {
        auto next_iter = std::next(it);
        Element& other_el = *it;
        std::string key = other_el.key;
        if (search_.find(other_el.key) == search_.end()) {
            elements_.splice(elements_.end(), other.elements_, it);
            ListIterator other_it = std::prev(elements_.end());
            search_[key] = other_it;
        }
        it = next_iter;
    }
    while (elements_.size() > capacity_) {
        bool all_deleted = false;

        for (auto it = elements_.begin(); it != elements_.end(); ++it) {
            if (!it->is_pom) {
                search_.erase(it->key);
                elements_.erase(it);
                all_deleted = true;
                break;
            }
        }
        if (!all_deleted) {
            break;
        }
    }
}
