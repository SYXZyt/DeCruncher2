#include <DeCruncher/PackageAPI.h>
#include <iostream>

#include <vector>
#include <iostream>
#include <cstring>

int main()
{
	decrunch_PackageCollection* packages = decrunch_PackageCollection_Create();
	//DeCruncher::PackageCollection packages;
	try
	{
		decrunch_PackageCollection_LoadPackage(packages, "TextFile.pak");
		//packages.LoadPackage("TextFile.pak");
	}
	catch (const std::exception& e)
	{
		std::cerr << "Error: " << e.what() << '\n';
		return 1;
	}

	size_t size;
	void* data = decrunch_PackageCollection_GetFile(packages, "testA.txt", &size);
	//void* data = packages.GetFile("testA.txt", size);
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

	data = decrunch_PackageCollection_GetFile(packages, "FolderTest/testB.txt", &size);
	//data = packages.GetFile("FolderTest/testB.txt", size);
	if (data)
	{
		std::cout << "File size: " << size << '\n';
		std::cout << "File data: " << std::string((char*)data, size) << '\n';
	}
	else
	{
		std::cout << "File not found\n";
	}

	data = decrunch_PackageCollection_GetFile(packages, "large.txt", &size);
	//data = packages.GetFile("large.txt", size);
	if (data)
	{
		std::cout << "File size: " << size << '\n';
		std::cout << "File data: " << std::string((char*)data, size) << '\n';
	}
	else
	{
		std::cout << "File not found\n";
	}

	data = decrunch_PackageCollection_GetFile(packages, "bunker.json", &size);
	//data = packages.GetFile("bunker.json", size);
	if (data)
	{
		std::cout << "File size: " << size << '\n';
		std::cout << "File data: " << std::string((char*)data, size) << '\n';
	}
	else
	{
		std::cout << "File not found\n";
	}

	size_t count;
	char** files = decrunch_PackageCollection_GetFilesInDirectory(packages, "FolderTest/DirTest", &count);

	for (size_t i = 0; i < count; ++i)
		std::cout << "File in directory: " << files[i] << '\n';

	decrunch_PackageCollection_FreeFileArray(files, count);

	decrunch_PackageCollection_Destroy(packages);

	//std::vector<std::string> files = packages.GetFilesInDirectory("FolderTest/DirTest");
	/*for (const auto& file : files)
	{
		std::cout << "File in directory: " << file << '\n';
	}*/
}