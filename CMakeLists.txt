cmake_minimum_required(VERSION 3.8)
set(CMAKE_CXX_STANDARD 17)

project("DeCruncher")

set(ZLIB_SRC 
	src/DeCruncher/vendor/zlib/adler32.c
	src/DeCruncher/vendor/zlib/crc32.c
	src/DeCruncher/vendor/zlib/deflate.c
	src/DeCruncher/vendor/zlib/gzclose.c
	src/DeCruncher/vendor/zlib/gzlib.c
	src/DeCruncher/vendor/zlib/gzread.c
	src/DeCruncher/vendor/zlib/gzwrite.c
	src/DeCruncher/vendor/zlib/infback.c
	src/DeCruncher/vendor/zlib/inffast.c
	src/DeCruncher/vendor/zlib/inflate.c
	src/DeCruncher/vendor/zlib/inftrees.c
	src/DeCruncher/vendor/zlib/trees.c
	src/DeCruncher/vendor/zlib/uncompr.c
	src/DeCruncher/vendor/zlib/zutil.c
)

add_library(DeCruncher STATIC src/DeCruncher/Package.cpp "src/DeCruncher/Header.h" "src/DeCruncher/PackageCollection.h" "src/DeCruncher/ReadingHelper.h" "src/DeCruncher/Version.h" "src/DeCruncher/PackageCollection.cpp" "src/DeCruncher/Version.cpp" "src/DeCruncher/Compression.cpp" "src/DeCruncher/VirtualMemory.cpp")

if (WIN32)
	target_link_libraries(DeCruncher ${CMAKE_CURRENT_LIST_DIR}/lib/zlib.lib)
else()
	find_package(ZLIB REQUIRED)
	if (ZLIB_FOUND)
		target_include_directories(DeCruncher PUBLIC ${ZLIB_INCLUDE_DIRS})
		target_link_libraries(DeCruncher ${ZLIB_LIBRARIES})
	else()
		message(FATAL_ERROR "ZLIB not found")
	endif()
endif()

target_include_directories(DeCruncher
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/>
		$<INSTALL_INTERFACE:src/>
)

add_subdirectory(Test)