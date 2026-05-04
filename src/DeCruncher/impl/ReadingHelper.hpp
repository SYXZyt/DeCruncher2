#pragma once
#include <cstdint>

namespace DeCruncher::ReaderHelper
{
	union BytesToUInt16
	{
		uint16_t value;
		uint8_t bytes[2];
	};

	union BytesToUInt32
	{
		uint32_t value;
		uint8_t bytes[4];
	};

	union BytesToUInt64
	{
		uint64_t value;
		uint8_t bytes[8];
	};

	inline bool ReadBool(uint8_t*& data)
	{
		bool result = *data != 0;
		++data;

		return result;
	}

	inline uint16_t ReadUInt16(uint8_t* data, size_t& offset)
	{
		BytesToUInt16 result{};
		for (size_t i = 0; i < 2; ++i)
		{
			result.bytes[i] = data[offset];
			++offset;
		}

		return result.value;
	}

	inline uint16_t ReadUInt16(uint8_t*& data)
	{
		BytesToUInt16 result{};
		for (size_t i = 0; i < 2; ++i)
		{
			result.bytes[i] = *data;
			++data;
		}

		return result.value;
	}

	inline uint32_t ReadUInt32(uint8_t* data, size_t& offset)
	{
		BytesToUInt32 result{};
		for (size_t i = 0; i < 4; ++i)
		{
			result.bytes[i] = data[offset];
			++offset;
		}

		return result.value;
	}

	inline uint32_t ReadUInt32(uint8_t*& data)
	{
		BytesToUInt32 result{};
		for (size_t i = 0; i < 4; ++i)
		{
			result.bytes[i] = *data;
			++data;
		}

		return result.value;
	}

	inline uint64_t ReadUInt64(uint8_t* data, size_t& offset)
	{
		BytesToUInt64 result{};
		for (size_t i = 0; i < 8; ++i)
		{
			result.bytes[i] = data[offset];
			++offset;
		}

		return result.value;
	}

	inline uint64_t ReadUInt64(uint8_t*& data)
	{
		BytesToUInt64 result{};
		for (size_t i = 0; i < 8; ++i)
		{
			result.bytes[i] = *data;
			++data;
		}

		return result.value;
	}

	inline std::string ReadNullTerminatedString(uint8_t*& data)
	{
		std::string result;
		while (*data != '\0')
		{
			result += *data;
			++data;
		}

		++data;
		return result;
	}
}