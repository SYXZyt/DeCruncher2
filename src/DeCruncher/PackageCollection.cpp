#include "PackageCollection.h"

using namespace DeCruncher;

void DeCruncher::PackageCollection::LoadPackage(const std::string& filename)
{
	Package* package = new Package(filename);
#ifdef _DEBUG
	mPackages[filename] = package;
#else
	mPackages[StringHash(filename)] = package;
#endif
}

std::vector<std::string> DeCruncher::PackageCollection::GetFilesInDirectory(const std::string& directory)
{
	std::vector<std::string> files;
	for (auto& package : mPackages)
	{
		auto packageFiles = package.second->GetFilesInDirectory(directory);
		files.insert(files.end(), packageFiles.begin(), packageFiles.end());
	}

	return files;
}

void* DeCruncher::PackageCollection::GetFile(const std::string& filename, size_t& size)
{
	for (auto& package : mPackages)
		if (package.second->HasFile(filename))
			return package.second->GetFileData(filename, size);

	size = 0ull;
	return nullptr;
}

void DeCruncher::PackageCollection::RemovePackage(const std::string& filename)
{
#ifdef _DEBUG
	if (mPackages.find(filename) != mPackages.end())
	{
		delete mPackages[filename];
		mPackages.erase(filename);
	}
#else
	if (mPackages.find(StringHash(filename)) != mPackages.end())
	{
		delete mPackages[StringHash(filename)];
		mPackages.erase(StringHash(filename));
	}
#endif
}

void DeCruncher::PackageCollection::Clear()
{
	for (auto& package : mPackages)
		delete package.second;

	mPackages.clear();
}

std::vector<std::string> DeCruncher::PackageCollection::GetAllFiles() const
{
	std::vector<std::string> files;
	for (const auto& package : mPackages)
	{
		auto packageFiles = package.second->GetAllFiles();
		files.insert(files.end(), packageFiles.begin(), packageFiles.end());
	}

	return files;
}

std::optional<bool> DeCruncher::PackageCollection::IsFileCompressed(const std::string& filename) const
{
	for (const auto& package : mPackages)
	{
		if (package.second->HasFile(filename))
			return package.second->IsFileCompressed(filename);
	}

	return std::nullopt;
}