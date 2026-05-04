#pragma once
#include <DeCruncher/DeCruncher.h>

DECRUNCH_BEGIN

typedef struct decrunch_PackageCollection decrunch_PackageCollection;

DECRUNCH_API extern decrunch_PackageCollection* decrunch_PackageCollection_Create();
DECRUNCH_API extern void decrunch_PackageCollection_Destroy(decrunch_PackageCollection* collection);

DECRUNCH_API extern void decrunch_PackageCollection_LoadPackage(decrunch_PackageCollection* collection, const char* filename);
DECRUNCH_API extern char** decrunch_PackageCollection_GetFilesInDirectory(decrunch_PackageCollection* collection, const char* dir, size_t* count);
DECRUNCH_API extern char** decrunch_PackageCollection_GetAllFiles(decrunch_PackageCollection* collection, size_t* count);

DECRUNCH_API extern void decrunch_PackageCollection_FreeFileArray(char** array, size_t count);

DECRUNCH_API extern void decrunch_PackageCollection_RemovePackage(decrunch_PackageCollection* collection, const char* filename);
DECRUNCH_API extern void decrunch_PackageCollection_Clear(decrunch_PackageCollection* collection);

DECRUNCH_API extern void* decrunch_PackageCollection_GetFile(decrunch_PackageCollection* collection, const char* filename, size_t* size);

DECRUNCH_END