#pragma once
#include <DeCruncher/DeCruncher.h>
#include <DeCruncher/Package.h>
#include <unordered_map>
#include <optional>
#include <DeCruncher/StringHash.h>

namespace DeCruncher
{
	class PackageCollection final
	{
	private:
#ifdef _DEBUG
		std::unordered_map<std::string, class Package*> mPackages; //When debbugging, use string keys so we can see the name of the package in the debugger
#else
		std::unordered_map<uint64_t, class Package*> mPackages;
#endif

	public:
		void LoadPackage(const std::string& filename);
		std::vector<std::string> GetFilesInDirectory(const std::string& directory);
		std::vector<std::string> GetAllFiles() const;

		class Package* GetPackage(const std::string& filename)
		{
#ifdef _DEBUG
			auto it = mPackages.find(filename);
#else
			auto it = mPackages.find(StringHash(filename));
#endif
			if (it != mPackages.end())
				return it->second;

			return nullptr;
		}

		void RemovePackage(const std::string& filename);
		void Clear();

		//Returns nullopt if the file does not exist
		std::optional<bool> IsFileCompressed(const std::string& filename) const;

		void* GetFile(const std::string& filename, size_t& size);
	};
}