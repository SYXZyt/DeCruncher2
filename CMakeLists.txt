cmake_minimum_required(VERSION 3.10)
project("DeCruncher")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(LIBRARY_OUTPUT_PATH "${CMAKE_BINARY_DIR}")
set(EXECUTABLE_OUTPUT_PATH "${CMAKE_BINARY_DIR}")

if (DEFINED ENV{VCPKG_ROOT})
	set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
	set(VCPKG_TARGET_TRIPLET "x64-windows")
	message("Using toolchain ${CMAKE_TOOLCHAIN_FILE}")
endif ()

find_package(ZLIB REQUIRED)

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

set(DECRUNCHER_SRC
	src/DeCruncher/impl/Package.cpp
	src/DeCruncher/impl/Header.hpp
	src/DeCruncher/impl/PackageCollection.hpp
	src/DeCruncher/impl/ReadingHelper.hpp
	src/DeCruncher/impl/Version.hpp
	src/DeCruncher/impl/Version.cpp
	src/DeCruncher/impl/PackageCollection.cpp
	src/DeCruncher/impl/Compression.cpp
	src/DeCruncher/impl/VirtualMemory.cpp
 "src/DeCruncher/PackageAPI.cpp")

add_library(DeCruncher_static STATIC ${DECRUNCHER_SRC})
add_library(DeCruncher SHARED ${DECRUNCHER_SRC})

target_link_libraries(DeCruncher_static PRIVATE ZLIB::ZLIB)
target_link_libraries(DeCruncher PRIVATE ZLIB::ZLIB)

target_compile_definitions(DeCruncher PRIVATE DECRUNCH2_EXPORTS)

target_include_directories(DeCruncher
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/>
		$<INSTALL_INTERFACE:src/>
)

target_include_directories(DeCruncher_static
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/>
		$<INSTALL_INTERFACE:src/>
)

add_subdirectory(Test)