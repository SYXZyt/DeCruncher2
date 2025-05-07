#include <stdexcept>
#include "VirtualMemory.h"

#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#error "Add support for this platform"
#endif

using namespace DeCruncher;

VirtualMemory& DeCruncher::VirtualMemory::operator=(VirtualMemory&& other)
{
	if (this != &other)
	{
		if (mVMemPtr)
		{
			VirtualFree(mVMemPtr, 0, MEM_RELEASE);
			mVMemPtr = nullptr;
		}

		mVMemPtr = other.mVMemPtr;
		mSize = other.mSize;
		other.mVMemPtr = nullptr;
		other.mSize = 0;
	}

	return *this;
}

DeCruncher::VirtualMemory::VirtualMemory(uint8_t* data, size_t size)
{
	mSize = size;
	mVMemPtr = VirtualAlloc(nullptr, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (!mVMemPtr)
		throw std::runtime_error("Failed to allocate virtual memory");

	memcpy(mVMemPtr, data, size);
}

DeCruncher::VirtualMemory::VirtualMemory(VirtualMemory&& other)
{
	mVMemPtr = other.mVMemPtr;
	mSize = other.mSize;

	other.mVMemPtr = nullptr;
	other.mSize = 0;
}

DeCruncher::VirtualMemory::~VirtualMemory()
{
	if (mVMemPtr)
	{
		VirtualFree(mVMemPtr, 0, MEM_RELEASE);
		mVMemPtr = nullptr;
	}
}