#include <DeCruncher/DeCruncher.h>
#include <iostream>

int main()
{
	DeCruncher::PackageCollection packages;
	try
	{
		packages.LoadPackage("TextFile.crunch");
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
}