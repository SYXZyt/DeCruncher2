#pragma once
#include <DeCruncher/DeCruncher.h>

namespace DeCruncher
{
	struct Header
	{
		uint32_t magic;
		uint32_t version;
		uint16_t priority = 0;
		uint64_t fileCount;
		uint64_t fileTableOffset;
		uint64_t dataOffset; //File offsets are relative to this, so we need to store it
	};
}