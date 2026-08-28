#pragma once
#include <unordered_map>
#include <string>
#include <vector>
#include <DeCruncher/impl/Header.hpp>
#include <DeCruncher/impl/VirtualMemory.hpp>
#include <DeCruncher/impl/ReadingHelper.hpp>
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
		std::unordered_map<std::string, FileDataInfo> mFileData;
		std::unordered_map<std::string, VirtualMemory> mDecompressedData;

		std::string mFilename;
		Header mHeader{};
		uint64_t mFileNameHash = 0ull;
		DC_HANDLE mFileMap;
		uint8_t* mFileDataPtr = nullptr;
		size_t mFileSize = 0ull;

		void LoadData();

	public:
		uint16_t Priority() const {
			return mHeader.priority;
		}

		const std::string& Filename() const {
			return mFilename;
		}

		bool HasFile(const std::string& filename) const;
		void* GetFileData(const std::string& filename, uint64_t& size) const;

		std::optional<bool> IsFileCompressed(const std::string& filename) const;

		std::vector<std::string> GetFilesInDirectory(const std::string& directory) const;
		std::vector<std::string> GetAllFiles() const;

		Package(const std::string& filename);
		~Package();
	};
}