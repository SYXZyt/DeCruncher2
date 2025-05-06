#pragma once
#include <unordered_map>
#include <string>
#include <DeCruncher/Header.h>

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
		std::unordered_map<uint64_t, FileDataInfo> mFileData;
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