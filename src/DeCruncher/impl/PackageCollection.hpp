#pragma once
#include <DeCruncher/impl/DeCruncher.hpp>
#include <DeCruncher/impl/Package.hpp>
#include <unordered_map>
#include <optional>
#include <DeCruncher/impl/StringHash.hpp>

namespace DeCruncher
{
	class PackageCollection final
	{
	private:
		std::unordered_map<std::string, class Package*> mPackages;
		std::vector<Package*> mPackagesPrioritySorted;

	public:
		void LoadPackage(const std::string& filename);
		std::vector<std::string> GetFilesInDirectory(const std::string& directory);
		std::vector<std::string> GetAllFiles() const;

		class Package* GetPackage(const std::string& filename)
		{
			auto it = mPackages.find(filename);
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