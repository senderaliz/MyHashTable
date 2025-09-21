#pragma once

#include "MyHashTable.h"
#include <iostream>


template <typename Key, typename Value, typename Hasher>
MyHashTable<Key, Value, Hasher>::MyHashTable(size_t numBuckets)
{
	_numPair = 0;
	_numBuckets = numBuckets;
	_numCollisions = 0;
	_isInit = true;
	table = std::vector<std::list<std::pair<Key, Value>>>(_numBuckets);
}

template <typename Key, typename Value, typename Hasher >
void MyHashTable<Key, Value, Hasher>::insert(const Key& key, const Value& value)
{
	if (_numPair > _numBuckets * 0.8)
	{
		reHash();
	}

	size_t index = findHash(key, _numBuckets);
	for (auto& i : table[index])
	{
		if (i.first == key)
		{
			i.second = value;
			return;
		}
	}
	if (!table[index].empty())
	{
		_numCollisions += table[index].size();
	}
	table[index].push_back(std::make_pair(key, value));
	_numPair++;
}

template<typename Key, typename Value, typename Hasher>
inline Value* MyHashTable<Key, Value, Hasher>::find(const Key& key)
{
	size_t index = findHash(key, _numBuckets);
	for (auto& i : table[index])
	{
		if (i.first == key)
		{
			return &i.second;
		}
	}
	return nullptr;
}

template<typename Key, typename Value, typename Hasher>
inline bool MyHashTable<Key, Value, Hasher>::removePair(const Key& key, bool removeAll)
{
	return removeRealisation(key, nullptr, removeAll);
}

template<typename Key, typename Value, typename Hasher>
inline bool MyHashTable<Key, Value, Hasher>::removePair(const Key& key, const Value& value, bool removeAll)
{
	return removeRealisation(key, &value, removeAll);
}

template<typename Key, typename Value, typename Hasher>
inline size_t MyHashTable<Key, Value, Hasher>::countPairs() const
{
	return _numPair;
}

template<typename Key, typename Value, typename Hasher>
inline size_t MyHashTable<Key, Value, Hasher>::countBuckets() const
{
	return _numBuckets;
}

template<typename Key, typename Value, typename Hasher>
inline size_t MyHashTable<Key, Value, Hasher>::collisions() const
{
	return _numCollisions;
}

template<typename Key, typename Value, typename Hasher>
inline bool MyHashTable<Key, Value, Hasher>::status() const
{
	return _isInit;
}

template<typename Key, typename Value, typename Hasher>
inline void MyHashTable<Key, Value, Hasher>::decrementCollision(size_t index)
{
	size_t size_before = table[index].size();
	if (size_before > 1)
	{
		_numCollisions -= (size_before - 1);
	}
}

template<typename Key, typename Value, typename Hasher>
inline bool MyHashTable<Key, Value, Hasher>::removeRealisation(const Key& key, const Value* value, bool removeAll)
{
	size_t index = findHash(key, _numBuckets);
	bool removed = false;
	auto& bucket = table[index];

	auto it = bucket.begin();
	while (it != bucket.end())
	{
		if (it->first == key && (value == nullptr || it->second == *value))
		{
			decrementCollision(index);
			it = bucket.erase(it);
			_numPair--;
			removed = true;

			if (!removeAll)
				break;
		}
		else
		{
			++it;
		}
	}
	return removed;
}

template<typename Key, typename Value, typename Hasher>
inline size_t MyHashTable<Key, Value, Hasher>::findHash(const Key& key, size_t _numBuckets)
{
	return hasher(key) % _numBuckets;
}

template<typename Key, typename Value, typename Hasher>
inline void MyHashTable<Key, Value, Hasher>::reHash()
{
	std::vector<std::list<std::pair<Key, Value>>> oldTable = std::move(table);
	_numPair = 0;
	_numCollisions = 0;
	_numBuckets *= 2;
	table.resize(_numBuckets);
	_numCollisions = 0;
	for (auto& bucket : oldTable)
	{
		for (auto& pair : bucket)
		{
			insert(pair.first, pair.second); 
		}
	}
}
