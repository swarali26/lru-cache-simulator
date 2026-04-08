#pragma once
#include <unordered_map>
#include <list>
#include <utility>

template<typename K, typename V>
class LRUCache {
    int capacity;
    std::list<std::pair<K,V>> dll;
    std::unordered_map<K, typename std::list<std::pair<K,V>>::iterator> map;

public:
    explicit LRUCache(int cap) : capacity(cap) {}

    V get(const K& key) {
        auto it = map.find(key);
        if (it == map.end()) return V{-1};
        dll.splice(dll.begin(), dll, it->second);
        return it->second->second;
    }

    void put(const K& key, const V& val) {
        if (map.count(key)) {
            dll.splice(dll.begin(), dll, map[key]);
            map[key]->second = val;
        } else {
            if ((int)dll.size() == capacity) {
                map.erase(dll.back().first);
                dll.pop_back();
            }
            dll.emplace_front(key, val);
            map[key] = dll.begin();
        }
    }

    void printCache() {
        std::cout << "[ ";
        for (auto& p : dll) std::cout << p.first << ":" << p.second << " ";
        std::cout << "] (MRU → LRU)\n";
    }

    int size() const { return dll.size(); }
};