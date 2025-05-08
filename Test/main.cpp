#include <DeCruncher/DeCruncher.h>
#include <iostream>

#include <vector>
#include <iostream>
#include <DeCruncher/vendor/Zlib/zlib.h>
#include <cstring>

int main()
{
	DeCruncher::PackageCollection packages;
	try
	{
		packages.LoadPackage("TextFile.pak");
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}

	size_t size;
	void* data = packages.GetFile("testA.txt", size);
	if (data)
	{
		auto s = std::string((char*)data, size);

		std::cout << "File size: " << size << '\n';
		std::cout << "File data: " << std::string((char*)data, size) << '\n';
	}
	else
	{
		std::cout << "File not found\n";
	}

	data = packages.GetFile("FolderTest/testB.txt", size);
	if (data)
	{
		std::cout << "File size: " << size << '\n';
		std::cout << "File data: " << std::string((char*)data, size) << '\n';
	}
	else
	{
		std::cout << "File not found\n";
	}

	data = packages.GetFile("large.txt", size);
	if (data)
	{
		std::cout << "File size: " << size << '\n';
		std::cout << "File data: " << std::string((char*)data, size) << '\n';
	}
	else
	{
		std::cout << "File not found\n";
	}

	data = packages.GetFile("bunker.json", size);
	if (data)
	{
		std::cout << "File size: " << size << '\n';
		std::cout << "File data: " << std::string((char*)data, size) << '\n';
	}
	else
	{
		std::cout << "File not found\n";
	}


	std::vector<std::string> files = packages.GetFilesInDirectory("FolderTest/DirTest");
	for (const auto& file : files)
	{
		std::cout << "File in directory: " << file << '\n';
	}
}