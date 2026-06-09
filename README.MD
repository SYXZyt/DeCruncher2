# DeCruncher2
This is a library for loading files created with [Cruncher](https://github.com/SYXZyt/Cruncher2)
It will read packkages from disk and use memory mapping to read the contents as a pointer. Packages can contain compressed data so this will use zlib to decompress the data and store it using virtual memory.

## Building
This library uses CMake for building. If you are on Windows, you'll need vcpkg for building and linking zlib.
You can add this as a subdirectory of your app using `add_subdirectory` in your cmake.

If you are on Windows, you'll need to set the `VCPKG_ROOT` environment variable. I recommend adding this as a system variable. This may not be needed for your vcpkg, but it is the only way I have ever gotten it to work.

## Using

This library while implemented in C++ uses a C api so that it can easily be ported to any language.

See `src/DeCruncher/PackageAPI.h` for the full api available.

```c

int main()
{
	// This is a collection of multiple packages
	decrunch_PackageCollection* packages = decrunch_PackageCollection_Create();

	// Multiple packages can be loaded
	decrunch_PackageCollection_LoadPackage(packages, "package1.pkg");
	decrunch_PackageCollection_LoadPackage(packages, "package2.pkg");

	{
		size_t count;

		// Get a list of all files in the given directiory. This will be across all packages
		char** files = decrunch_PackageCollection_GetFilesInDirectory(packages,  "Foo/Bar", &count);

		// Don't forget to free the data
		decrunch_PackageCollection_FreeFileArray(files, count);

		// We can also get every file loaded across all packages
		files = decrunch_PackageCollection_GetAllFiles(packages, &count);
		decrunch_PackageCollection_FreeFileArray(files, count);
	}

	decrunch_PackageCollection_RemovePackage(packages, "package2.pkg");

	// Now lets actually get a file
	// The data is guarenteed to be uncompressed, and the size will be the uncompressed size
	// so no extra work is needed by us
	size_t sizeInBytes;
	void* myFile = decrunch_PackageCollection_GetFile(packages, "Foo/Bar/Baz.txt", &sizeInBytes);
	// Important to note that we do not free the pointer. The library will handle thats

	// We can remove all packages
	decrunch_PackageCollection_Clear(packages);
}

```