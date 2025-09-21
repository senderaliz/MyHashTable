#include "MyHashTable.h"
#include <iostream>
#include <string>
using namespace std;
int main()
{
	MyHashTable<int, string> table(4);

	cout << "Inserting elements" << endl;
	table.insert(1, "Number 1 data");
	table.insert(2, "Number 2 data");
	table.insert(3, "Number 3 data");
	table.insert(4, "Number 4 data");

	cout << "Number of elements: " << table.countPairs() << endl;
	cout << "Number of buckets: " << table.countBuckets() << endl;
	cout << "Number of collisions: " << table.collisions() << endl;
	cout << endl;

	cout << "Finding key - data" << endl;
	for (int i = 1; i <= 4; i++)
	{
		auto val = table.find(i);
		if (val)
		{
			cout << "Key: " << i << " , data: " << *val << endl;
		}

		else
		{
			cout << i << " - not found" << endl;
		}
	}
	cout << endl;

	cout << "Updating value for key [ 2 ] " << endl;
	table.insert(2, "(New data!)");
	cout << "Number 2 key data: " << *table.find(2) << endl;
	cout << endl;

	cout << "Removing element with key 3" << endl;


	if (table.removePair(3, false))
	{
		cout << "Key 3 removed successfully" << endl;
	}
	else
	{
		cout << "Key 3 not found" << endl;
	}

	auto val = table.find(3);
	cout << "find key [ 3 ]";
	if (val)
	{
		cout << " = found " << endl;
	}
	else
	{
		cout << "  = not found " << endl;
	}
	cout << endl;

	cout << "Number of pairs key-value: " << table.countPairs() << endl;
	cout << "Number of collisions: " << table.collisions() << endl;
	cout << endl;

	cout << "Inserting an extra 10 elements to trigger re-hashing" << endl;

	for (int i = 5; i <= 10; i++)
	{
		string str = "Number ";
		if (i < 10)
		{
			str += static_cast<char>('0' + i);
			str += " data";
		}
		else
		{
			str += '1';
			str += '0';
			str += " data";
		}
		table.insert(i, str);
	}

	cout << "Number of pairs key-value after rehash: " << table.countPairs() << endl;
	cout << "Number of buckets after rehash: " << table.countBuckets() << endl;
	cout << "Number of collisions after rehash: " << table.collisions() << endl;
	cout << endl;

	cout << "Checking all pairs key-value" << endl;
	for (int i = 1; i <= 10; i++)
	{
		auto val = table.find(i);
		if (val)
		{
			cout << i << " = " << *val << endl;
		}

		else
		{
			cout << i << " - not found" << endl;
		}
	}
	return 0;
}