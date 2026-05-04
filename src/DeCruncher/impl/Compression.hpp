#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>

namespace DeCruncher::Compression
{
	std::vector<uint8_t> Decompress(const uint8_t* compressedData, size_t compressedSize);
}