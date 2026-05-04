cmake_minimum_required(VERSION 3.8)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (DEFINED ENV{VCPKG_ROOT})
	set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
	set(VCPKG_TARGET_TRIPLET "x64-windows")
	message("Using toolchain ${CMAKE_TOOLCHAIN_FILE}")
endif ()

project("DeCruncher")

add_library(DeCruncher STATIC
	src/DeCruncher/Package.cpp
	src/DeCruncher/Header.h
	src/DeCruncher/PackageCollection.h
	src/DeCruncher/ReadingHelper.h
	src/DeCruncher/Version.h
	src/DeCruncher/Version.cpp
	src/DeCruncher/PackageCollection.cpp
	src/DeCruncher/Compression.cpp
	src/DeCruncher/VirtualMemory.cpp
)

target_include_directories(DeCruncher
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/>
		$<INSTALL_INTERFACE:src/>
)

add_subdirectory(Test)