#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>
#include <list>
#include <functional>
#include <string>

using namespace std;

template<typename K, typename V>
class HashTable {
private:
    struct KeyValuePair { 
        K key; 
        V value; 
        KeyValuePair(const K& k, const V& v) : key(k), value(v) {} 
    };
    
    vector<list<KeyValuePair>> buckets;
    size_t numBuckets;
    size_t size;
    
    size_t hashFunction(const K& key) const { 
        return hash<K>{}(key) % numBuckets; 
    }
    
    void rehash() {
        size_t newNumBuckets = numBuckets * 2;
        vector<list<KeyValuePair>> newBuckets(newNumBuckets);
        for (const auto& bucket : buckets) {
            for (const auto& pair : bucket) {
                size_t newIndex = hash<K>{}(pair.key) % newNumBuckets;
                newBuckets[newIndex].push_back(pair);
            }
        }
        buckets = move(newBuckets); 
        numBuckets = newNumBuckets;
    }
    
public:
    HashTable(size_t initialBuckets = 10) : numBuckets(initialBuckets), size(0) { 
        buckets.resize(numBuckets); 
    }
    
    void insert(const K& key, const V& value) {
        if (static_cast<double>(size) / numBuckets > 0.7) rehash();
        size_t index = hashFunction(key);
        for (auto& pair : buckets[index]) {
            if (pair.key == key) { 
                pair.value = value; 
                return; 
            }
        }
        buckets[index].emplace_back(key, value); 
        size++;
    }
    
    V* get(const K& key) {
        size_t index = hashFunction(key);
        for (auto& pair : buckets[index]) {
            if (pair.key == key) return &pair.value;
        }
        return nullptr;
    }
    
    bool contains(const K& key) const {
        size_t index = hashFunction(key);
        for (const auto& pair : buckets[index]) {
            if (pair.key == key) return true;
        }
        return false;
    }
    
    bool remove(const K& key) {
        size_t index = hashFunction(key);
        auto& bucket = buckets[index];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->key == key) { 
                bucket.erase(it); 
                size--; 
                return true; 
            }
        }
        return false;
    }
    
    size_t getSize() const { return size; }
    
    vector<K> keys() const {
        vector<K> allKeys;
        for (const auto& bucket : buckets) {
            for (const auto& pair : bucket) allKeys.push_back(pair.key);
        }
        return allKeys;
    }
};

#endif