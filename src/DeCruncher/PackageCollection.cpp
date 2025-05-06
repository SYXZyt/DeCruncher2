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

void* DeCruncher::PackageCollection::GetFile(const std::string& filename, size_t& size)
{
	for (auto& package : mPackages)
		if (package.second->HasFile(filename))
			return package.second->GetFileData(filename, size);

	size = 0ull;
	return nullptr;
}