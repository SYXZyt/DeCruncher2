#pragma once
#include <DeCruncher/DeCruncher.h>
#include <DeCruncher//Package.h>
#include <unordered_map>

namespace DeCruncher
{
	class PackageCollection final
	{
	private:
		std::unordered_map<uint64_t, class Package*> mPackages;

	public:
		void LoadPackage(const std::string& filename);

		void* GetFile(const std::string& filename, size_t& size);
	};
}