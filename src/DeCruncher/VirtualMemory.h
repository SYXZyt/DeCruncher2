#pragma once
#include <cstddef>

namespace DeCruncher
{
	class VirtualMemory
	{
	private:
		void* mVMemPtr = nullptr;
		size_t mSize = 0;

	public:
		void* GetPointer() const { return mVMemPtr; }
		size_t GetSize() const { return mSize; };

		VirtualMemory& operator=(VirtualMemory&& other);

		VirtualMemory() = default;
		VirtualMemory(uint8_t* data, size_t size);
		VirtualMemory(VirtualMemory&& other);
		~VirtualMemory();
	};
}