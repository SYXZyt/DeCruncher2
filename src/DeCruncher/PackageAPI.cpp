#include "PackageAPI.h"
#include <DeCruncher/impl/DeCruncher.hpp>

static DeCruncher::PackageCollection* Api2Impl(decrunch_PackageCollection* pkg) {
    return reinterpret_cast<DeCruncher::PackageCollection*>(pkg);
}

static decrunch_PackageCollection* Impl2Api(DeCruncher::PackageCollection* pkg) {
    return reinterpret_cast<decrunch_PackageCollection*>(pkg);
}

decrunch_PackageCollection* decrunch_PackageCollection_Create() {
    return Impl2Api(new DeCruncher::PackageCollection());
}

void decrunch_PackageCollection_Destroy(decrunch_PackageCollection* collection) {
    delete Api2Impl(collection);
}

void decrunch_PackageCollection_LoadPackage(decrunch_PackageCollection* collection, const char* filename) {
    Api2Impl(collection)->LoadPackage(filename);
}

char** decrunch_PackageCollection_GetFilesInDirectory(decrunch_PackageCollection* collection, const char* dir, size_t* count)
{
    std::vector<std::string> files = Api2Impl(collection)->GetFilesInDirectory(dir);

    *count = files.size();

    if (files.empty())
        return nullptr;

    char** result = new char* [files.size()];

    for (size_t i = 0; i < files.size(); ++i)
    {
        const std::string& str = files[i];

        size_t len = str.size() + 1; //Account for null term
        result[i] = new char[len];
        if (!result[i])
            continue;

        std::memcpy(result[i], str.c_str(), len);
    }

    return result;
}

char** decrunch_PackageCollection_GetAllFiles(decrunch_PackageCollection* collection, size_t* count)
{
    std::vector<std::string> files = Api2Impl(collection)->GetAllFiles();

    *count = files.size();

    if (files.empty())
        return nullptr;

    char** result = new char* [files.size()];

    for (size_t i = 0; i < files.size(); ++i)
    {
        const std::string& str = files[i];

        size_t len = str.size() + 1; //Account for null term
        result[i] = new char[len];
        if (!result[i])
            continue;

        std::memcpy(result[i], str.c_str(), len);
    }

    return result;
}

void decrunch_PackageCollection_FreeFileArray(char** array, size_t count)
{
    if (!array)
        return;

    for (size_t i = 0; i < count; ++i)
        delete[] array[i];

    delete[] array;
}

void decrunch_PackageCollection_RemovePackage(decrunch_PackageCollection* collection, const char* filename) {
    Api2Impl(collection)->RemovePackage(filename);
}

void decrunch_PackageCollection_Clear(decrunch_PackageCollection* collection) {
    Api2Impl(collection)->Clear();
}

void* decrunch_PackageCollection_GetFile(decrunch_PackageCollection* collection, const char* filename, size_t* size)
{
    size_t& s = *size;
    return Api2Impl(collection)->GetFile(filename, s);
}