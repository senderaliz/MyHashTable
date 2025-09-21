#pragma once
#include <string>

template<typename TypeHash>
struct CustomHash
{
	size_t operator()(const TypeHash& key) const;
};

template<>
struct CustomHash<std::string>
{
	size_t operator()(const std::string& key) const;
};

#include "CustomHash.inl"

class Persone
{
public:
	int GetInt()
	{
		return _x;
	}
protected:
	int _x = 123;
};

class Persone2 : public Persone
{
public:
	int GetInt()
	{
		return _x + _y;
	}
private:
	int _y = 3;
};
