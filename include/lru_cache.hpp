#pragma once
#include <cstddef>
#include <list>
#include <optional>
#include <stdexcept>
#include <unordered_map>
#include <utility>

// Header-only LRU (least recently used) cache.
// get and put run in O(1): a hash map points into a linked list that keeps
// entries in order, most recently used first.
template <typename K, typename V>
class LruCache {
public:
    explicit LruCache(std::size_t capacity) : capacity_(capacity) {
        if (capacity == 0) throw std::invalid_argument("capacity must be > 0");
    }

    // Returns the value and marks it as most recently used.
    std::optional<V> get(const K& key) {
        auto it = index_.find(key);
        if (it == index_.end()) { ++misses_; return std::nullopt; }
        ++hits_;
        items_.splice(items_.begin(), items_, it->second);
        return it->second->second;
    }

    // Inserts or updates. Evicts the least recently used entry when full.
    void put(const K& key, V value) {
        auto it = index_.find(key);
        if (it != index_.end()) {
            it->second->second = std::move(value);
            items_.splice(items_.begin(), items_, it->second);
            return;
        }
        if (items_.size() == capacity_) {
            index_.erase(items_.back().first);
            items_.pop_back();
            ++evictions_;
        }
        items_.emplace_front(key, std::move(value));
        index_[key] = items_.begin();
    }

    bool contains(const K& key) const { return index_.count(key) > 0; }

    bool erase(const K& key) {
        auto it = index_.find(key);
        if (it == index_.end()) return false;
        items_.erase(it->second);
        index_.erase(it);
        return true;
    }

    void clear() { items_.clear(); index_.clear(); }

    std::size_t size() const { return items_.size(); }
    std::size_t capacity() const { return capacity_; }
    std::size_t hits() const { return hits_; }
    std::size_t misses() const { return misses_; }
    std::size_t evictions() const { return evictions_; }

private:
    using Item = std::pair<K, V>;
    std::size_t capacity_;
    std::list<Item> items_;
    std::unordered_map<K, typename std::list<Item>::iterator> index_;
    std::size_t hits_ = 0, misses_ = 0, evictions_ = 0;
};
