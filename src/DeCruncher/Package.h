#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include <DeCruncher/Header.h>
#include <DeCruncher/VirtualMemory.h>
#include <optional>

#ifdef WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>
#endif

#ifdef WIN32
#define DC_HANDLE HANDLE
#define DC_INVALID_HANDLE INVALID_HANDLE_VALUE
#else
#define DC_HANDLE int
#define DC_INVALID_HANDLE (-1)
#endif

namespace DeCruncher
{
	struct FileDataInfo
	{
		std::string fileName;
		uint64_t offset;
		uint64_t size;
	};

	class Package final
	{
	private:
#ifdef _DEBUG
		std::unordered_map<std::string, FileDataInfo> mFileData; //When debugging, use string keys so we can see the name of the package in the debugger
		std::unordered_map<std::string, VirtualMemory> mDecompressedData;
#else
		std::unordered_map<uint64_t, FileDataInfo> mFileData;
		std::unordered_map<uint64_t, VirtualMemory> mDecompressedData;
#endif
		Header header;
		uint64_t mFileNameHash = 0ull;
		DC_HANDLE mFileMap;
		uint8_t* mFileDataPtr = nullptr;
		size_t mFileSize = 0ull;

		void LoadData();

	public:
		bool HasFile(const std::string& filename) const;
		void* GetFileData(const std::string& filename, uint64_t& size) const;

		std::optional<bool> IsFileCompressed(const std::string& filename) const;

		std::vector<std::string> GetFilesInDirectory(const std::string& directory) const;
		std::vector<std::string> GetAllFiles() const;

		Package(const std::string& filename);
		~Package();
	};
}