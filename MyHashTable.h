#pragma once
#include <vector>
#include <list>
#include <utility>
#include <optional>

template<typename Key, typename Value, typename Hasher = std::hash<Key>>
class MyHashTable {
public:
	MyHashTable(size_t numBuckets = 50);
	MyHashTable(const MyHashTable& other) = default;
	MyHashTable(MyHashTable&& other) = default;
	MyHashTable& operator=(const MyHashTable& other) = default;
	MyHashTable& operator=(MyHashTable&& other) = default;

	void insert(const Key& key, const Value& value);
	Value* find(const Key& key);

	bool removePair(const Key& key, bool removeAll);
	bool removePair(const Key& key, const Value& value, bool removeAll);
	
	size_t countPairs() const;
	size_t countBuckets() const;
	size_t collisions() const;
	bool status() const;


private:
	size_t _numPair;
	size_t _numBuckets;
	size_t _numCollisions;
	bool _isInit;
	std::vector<std::list<std::pair<Key, Value>>> table;
	Hasher hasher;

	void decrementCollision(size_t index);
	bool removeRealisation(const Key& key, const Value* value, bool removeAll);
	size_t findHash (const Key& key, size_t _numBuckets);
	void reHash();
};

#include "MyHashTable.Inl"