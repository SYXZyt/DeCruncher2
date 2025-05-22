#include "VirtualMemory.h"
#include <stdexcept>
#include <cstring>

#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/mman.h>
#include <unistd.h>
#endif

static void mgVirtualFree(void* ptr, size_t size)
{
#ifdef WIN32
	VirtualFree(ptr, 0, MEM_RELEASE);
#else
	munmap(ptr, size);
#endif
}

static void* mgVirtualAlloc(uint8_t* data, size_t size)
{
	void* addr;

#ifdef WIN32
	addr = VirtualAlloc(nullptr, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
#else
	addr = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
#endif

	if (!addr)
		throw std::runtime_error("Failed to allocate virtual memory");

	memcpy(addr, data, size);
	return addr;
}

using namespace DeCruncher;


VirtualMemory& DeCruncher::VirtualMemory::operator=(VirtualMemory&& other) noexcept
{
	if (this != &other)
	{
		if (mVMemPtr)
		{
			mgVirtualFree(mVMemPtr, 0);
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
	mVMemPtr = mgVirtualAlloc(nullptr, size);

	memcpy(mVMemPtr, data, size);
}

DeCruncher::VirtualMemory::VirtualMemory(VirtualMemory&& other) noexcept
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
		mgVirtualFree(mVMemPtr, 0);
		mVMemPtr = nullptr;
	}
}