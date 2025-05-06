#pragma once
#include <string>
#include <DeCruncher/DeCruncher.h>

namespace DeCruncher
{
	inline uint16_t get16bits(const char* data)
	{
		return (uint16_t)(
			(uint8_t)data[0] |
			(uint8_t)data[1] << 8);
	}

	inline uint64_t StringHash(const std::string& str)
	{
		const char* data = str.data();
		int len = (int)str.size();

		if (len <= 0 || data == nullptr)
			return 0;

		uint64_t hash = (uint64_t)len;
		uint64_t tmp;
		int rem = len & 3;
		len >>= 2;

		while (len-- > 0)
		{
			hash += get16bits(data);
			tmp = ((uint64_t)get16bits(data + 2) << 11) ^ hash;
			hash = (hash << 16) ^ tmp;
			data += 4;
			hash += hash >> 11;
		}

		switch (rem)
		{
			case 3:
				hash += get16bits(data);
				hash ^= hash << 16;
				hash ^= (uint64_t)((int8_t)data[2]) << 18;
				hash += hash >> 11;
				break;
			case 2:
				hash += get16bits(data);
				hash ^= hash << 11;
				hash += hash >> 17;
				break;
			case 1:
				hash += (int8_t)*data;
				hash ^= hash << 10;
				hash += hash >> 1;
				break;
		}

		hash ^= hash << 3;
		hash += hash >> 5;
		hash ^= hash << 4;
		hash += hash >> 17;
		hash ^= hash << 25;
		hash += hash >> 6;

		return hash;
	}
}