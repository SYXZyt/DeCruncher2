#include "PackageCollection.hpp"
#include <algorithm>

using namespace DeCruncher;

void DeCruncher::PackageCollection::LoadPackage(const std::string& filename)
{
	Package* package = new Package(filename);
	mPackages[filename] = package;
	mPackagesPrioritySorted.push_back(package);

	std::sort(mPackagesPrioritySorted.begin(), mPackagesPrioritySorted.end(), [](Package* a, Package* b)
		{
			if (a->Priority() != b->Priority())
				return a->Priority() > b->Priority();

			return a < b;
		});
}

std::vector<std::string> DeCruncher::PackageCollection::GetFilesInDirectory(const std::string& directory)
{
	std::vector<std::string> files;
	for (auto& package : mPackagesPrioritySorted)
	{
		auto packageFiles = package->GetFilesInDirectory(directory);
		files.insert(files.end(), packageFiles.begin(), packageFiles.end());
	}

	return files;
}

void* DeCruncher::PackageCollection::GetFile(const std::string& filename, size_t& size)
{
	for (auto& package : mPackagesPrioritySorted)
		if (package->HasFile(filename))
		{
			uint64_t fileSize = 0ull;
			void* data = package->GetFileData(filename, fileSize);
			size = static_cast<size_t>(fileSize);
			return data;
		}

	size = 0ull;
	return nullptr;
}

void DeCruncher::PackageCollection::RemovePackage(const std::string& filename)
{
	{
		auto it = std::find_if(mPackagesPrioritySorted.begin(), mPackagesPrioritySorted.end(), [&filename](Package* p) { return p->Filename() == filename; });
		if (it != mPackagesPrioritySorted.end())
			mPackagesPrioritySorted.erase(it);
	}

	auto found = mPackages.find(filename);
	if (found != mPackages.end())
	{
		delete found->second;
		mPackages.erase(found);
	}
}

void DeCruncher::PackageCollection::Clear()
{
	for (auto& package : mPackages)
		delete package.second;

	mPackages.clear();
	mPackagesPrioritySorted.clear();
}

std::vector<std::string> DeCruncher::PackageCollection::GetAllFiles() const
{
	std::vector<std::string> files;
	for (const auto& package : mPackagesPrioritySorted)
	{
		auto packageFiles = package->GetAllFiles();
		files.insert(files.end(), packageFiles.begin(), packageFiles.end());
	}

	return files;
}

std::optional<bool> DeCruncher::PackageCollection::IsFileCompressed(const std::string& filename) const
{
	for (const auto& package : mPackagesPrioritySorted)
	{
		if (package->HasFile(filename))
			return package->IsFileCompressed(filename);
	}

	return std::nullopt;
}