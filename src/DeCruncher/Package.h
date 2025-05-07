#pragma once
#include <unordered_map>
#include <string>
#include <DeCruncher/Header.h>
#include <DeCruncher/VirtualMemory.h>

#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#error "TODO: Implement Linux support"
#endif

#ifdef WIN32
#define DC_HANDLE HANDLE
#define DC_INVALID_HANDLE INVALID_HANDLE_VALUE
#else
#define DC_HANDLE int
#define DC_INVALID_HANDLE -1
#endif

namespace DeCruncher
{
	/*
		How this works is that we load a package from disk, but rather than loading it into memory, we use virtual memory
	*/

	struct FileDataInfo
	{
		uint64_t offset;
		uint64_t size;
	};

	class Package final
	{
	private:
#ifdef _DEBUG
		std::unordered_map<std::string, FileDataInfo> mFileData; //When debbugging, use string keys so we can see the name of the package in the debugger
		std::unordered_map<std::string, VirtualMemory> mDecompressedData;
#else
		std::unordered_map<uint64_t, FileDataInfo> mFileData;
		std::unordered_map<uint64_t, VirtualMemory> mDecompressedData;
#endif
		Header header;
		uint64_t mFileNameHash = 0ull;
		DC_HANDLE mFileMap;
		uint8_t* mFileDataPtr = nullptr;

		void LoadData();

	public:
		bool HasFile(const std::string& filename) const;
		void* GetFileData(const std::string& filename, uint64_t& size) const;

		Package(const std::string& filename);
		~Package();
	};
}