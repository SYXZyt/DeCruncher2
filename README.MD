# DeCruncher2
This is a library for loading files created with [Cruncher](https://github.com/SYXZyt/Cruncher2)
It will read packkages from disk and use memory mapping to read the contents as a pointer. Packages can contain compressed data so this will use zlib to decompress the data and store it using virtual memory.

## Building
This library uses CMake for building. If you are on Windows, you'll need vcpkg for building and linking zlib.
You can add this as a subdirectory of your app using `add_subdirectory` in your cmake.

If you are on Windows, you'll need to set the `VCPKG_ROOT` environment variable. I recommend adding this as a system variable. This may not be needed for your vcpkg, but it is the only way I have ever gotten it to work.