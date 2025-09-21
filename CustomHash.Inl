#pragma once
#include "CustomHash.h"
#include <functional>

template<typename TypeHash>
inline size_t CustomHash<TypeHash>::operator()(const TypeHash& key) const
{
	return std::hash<TypeHash>{}(key);
}

inline size_t CustomHash<std::string>::operator()(const std::string& key) const
{
	size_t hash = 0;
	for (size_t c : key)
	{
		hash += static_cast<size_t>(c);
	}
	return hash;
}