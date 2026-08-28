#include "Package.hpp"
#include <stdexcept>
#include <filesystem>
#include <DeCruncher/impl/Version.hpp>
#include <DeCruncher/impl/StringHash.hpp>
#include <DeCruncher/impl/Compression.hpp>

using namespace DeCruncher;

void DeCruncher::Package::LoadData()
{
	uint8_t* data = mFileDataPtr;
	mHeader.magic = ReaderHelper::ReadUInt32(data);
	mHeader.version = ReaderHelper::ReadUInt32(data);

	Version packageVersion(mHeader.version);

	if (packageVersion.NoPatch() >= Version(3, 1, 0).NoPatch())
		mHeader.priority = ReaderHelper::ReadUInt16(data);

	mHeader.fileCount = ReaderHelper::ReadUInt64(data);
	mHeader.fileTableOffset = ReaderHelper::ReadUInt64(data);
	mHeader.dataOffset = ReaderHelper::ReadUInt64(data);

	//Before continuing, check for an invalid header by checking if the magic number is correct
	//If it isn't, then it likely means the file is corrupted or not a package file
	//The magic number should equate to "CRNC"
	if (mHeader.magic != 0x434E5243)
		throw std::runtime_error("Invalid package file");

	//Now we should validate the version that this package uses
	//If it is newer than the current version supported by this library, then we should throw an error
	//Since it may use features that are not supported by this library, or atleast this version
	//As of 2.2.2, the patch version will be guarenteed to be compatible with any version. So say we are 2.2.2, and we try to
	//load a 2.2.3 package. It will be ok. Only on same maj.min builds, so we can't load a 2.3.0.
	//Again this is only guarenteed for 2.2.2+

	if (Version::Current >= Version(2, 2, 2))
	{
		Version usNoPatch = Version::Current.NoPatch();
		Version themNoPatch = packageVersion.NoPatch();

		if (themNoPatch > usNoPatch)
			throw std::runtime_error("Package file version is too new for this library version");
	}
	else
	{
		if (packageVersion > Version::Current)
			throw std::runtime_error("Package file version is too new for this library version");
	}

	//The earlist version of this package format is 2.0.0
	//Earlier Cruncher1 packages are unsupported as they use a different format
	if (packageVersion < Version(2, 0, 0))
		throw std::runtime_error("Package file is not Cruncher2 format and cannot be opened");

	for (uint32_t i = 0; i < mHeader.fileCount; i++)
	{
		uint64_t hash = ReaderHelper::ReadUInt64(data);
		std::string fileName = ReaderHelper::ReadNullTerminatedString(data);
		uint64_t calculatedHash = StringHash(fileName);

		bool compressed = false;
		if (Version(mHeader.version) >= Version(2, 2, 0))
			compressed = ReaderHelper::ReadBool(data);

		uint64_t fileSize = ReaderHelper::ReadUInt64(data);
		uint64_t fileOffset = ReaderHelper::ReadUInt64(data);

		if (calculatedHash != hash)
			throw std::runtime_error("Calculated hash does not match hash from package file");

		FileDataInfo fileDataInfo{};
		fileDataInfo.offset = mHeader.dataOffset + fileOffset;
		fileDataInfo.size = fileSize;
		fileDataInfo.fileName = fileName;

		mFileData[fileName] = fileDataInfo;

		if (compressed)
		{
			uint8_t* compressed = mFileDataPtr + fileDataInfo.offset;
			size_t compressedSize = fileDataInfo.size;
			std::vector<uint8_t> decompressed = Compression::Decompress(compressed, compressedSize);

			VirtualMemory vrtMemory(decompressed.data(), decompressed.size());
			
			mDecompressedData[fileName] = std::move(vrtMemory);
		}
	}
}

bool DeCruncher::Package::HasFile(const std::string& filename) const
{
	return mFileData.find(filename) != mFileData.end();
}

void* DeCruncher::Package::GetFileData(const std::string& filename, uint64_t& size) const
{
	size_t fileNameHash = StringHash(filename);

	auto it = mFileData.find(filename);
	if (it == mFileData.end())
	{
		size = 0ull;
		return nullptr;
	}

	//If the file is compressed, we need to return the decompressed data
	auto itDecompressed = mDecompressedData.find(filename);
	if (itDecompressed != mDecompressedData.end())
	{
		const VirtualMemory& vmem = itDecompressed->second;
		size = vmem.GetSize();
		return vmem.GetPointer();
	}

	const FileDataInfo& fileDataInfo = it->second;
	size = fileDataInfo.size;
	uint8_t* data = mFileDataPtr + fileDataInfo.offset;

	return data;
}

std::optional<bool> DeCruncher::Package::IsFileCompressed(const std::string& filename) const
{
	if (!HasFile(filename))
		return std::nullopt;

	const FileDataInfo& fileDataInfo = 
		mFileData.at(filename);

	//If the version is less than 2.2.0, then we assume it is not compressed
	if (Version(mHeader.version) < Version(2, 2, 0))
		return false;

	//If the file is not in the map, then it means that the file is not compressed
	//This map only stores decompressed data for compressed files
	return mDecompressedData.find(fileDataInfo.fileName) != mDecompressedData.end() ? true : false;
}

static bool IsPathInSubdir(const std::string& path, const std::string& subdir)
{
	return path.find(subdir) != std::string::npos;
}

std::vector<std::string> DeCruncher::Package::GetFilesInDirectory(const std::string& directory) const
{
	std::vector<std::string> files;
	for (const auto& [key, value] : mFileData)
	{
		const std::string& fileName = value.fileName;
		
		if (IsPathInSubdir(fileName, directory))
			files.push_back(fileName);
	}

	return files;
}

DeCruncher::Package::Package(const std::string& filename) :
	mFilename(filename)
{
#ifdef WIN32
	HANDLE file = CreateFileA(
		filename.c_str(),
		GENERIC_READ,
		FILE_SHARE_READ,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (!std::filesystem::exists(filename))
		throw std::runtime_error("File does not exist");

	if (file == INVALID_HANDLE_VALUE)
		throw std::runtime_error("Failed to open file");

	size_t fileSize = 0ull;
	if (!GetFileSizeEx(file, (PLARGE_INTEGER)&fileSize))
	{
		CloseHandle(file);
		throw std::runtime_error("Failed to get file size");
	}

	if (!fileSize)
	{
		CloseHandle(file);
		throw std::runtime_error("File is empty");
	}

	mFileMap = CreateFileMappingA(
		file,
		NULL,
		PAGE_READONLY,
		0,
		0,
		NULL
	);

	if (!mFileMap)
	{
		CloseHandle(file);
		throw std::runtime_error("Failed to create file mapping");
	}

	mFileDataPtr = (uint8_t*)MapViewOfFile(
		mFileMap,
		FILE_MAP_READ,
		0,
		0,
		fileSize
	);

	CloseHandle(file);
#else
	mFileMap = open(filename.c_str(), O_RDONLY);
	if (mFileMap == DC_INVALID_HANDLE)
		throw std::runtime_error("Failed to open file");

	struct stat st{};
	if (fstat(mFileMap, &st) == -1)
	{
		close(mFileMap);
		throw std::runtime_error("Failed to get file size");
	}

	mFileDataPtr = (uint8_t*)mmap(
		nullptr,
		st.st_size,
		PROT_READ,
		MAP_PRIVATE,
		mFileMap,
		0
	);

	if (mFileDataPtr == MAP_FAILED)
	{
		close(mFileMap);
		throw std::runtime_error("Failed to map file");
	}

	mFileSize = st.st_size;

#endif

	LoadData();
}

DeCruncher::Package::~Package()
{
#ifdef WIN32
	UnmapViewOfFile(mFileDataPtr);
	mFileDataPtr = nullptr;

	if (mFileMap != DC_INVALID_HANDLE)
	{
		CloseHandle(mFileMap);
		mFileMap = DC_INVALID_HANDLE;
	}
#else
	if (mFileDataPtr)
		munmap(mFileDataPtr, mFileSize);

	if (mFileMap != DC_INVALID_HANDLE)
	{
		close(mFileMap);
		mFileMap = DC_INVALID_HANDLE;
	}

#endif
}

std::vector<std::string> DeCruncher::Package::GetAllFiles() const
{
	std::vector<std::string> files;
	for (const auto& [key, value] : mFileData)
	{
		const std::string& fileName = value.fileName;
		files.push_back(fileName);
	}

	return files;
}