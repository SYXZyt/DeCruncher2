cmake_minimum_required(VERSION 3.8)
set(CMAKE_CXX_STANDARD 17)

project("DeCruncher")

add_library(DeCruncher STATIC src/DeCruncher/Package.cpp "src/DeCruncher/Header.h" "src/DeCruncher/PackageCollection.h" "src/DeCruncher/ReadingHelper.h" "src/DeCruncher/Version.h" "src/DeCruncher/PackageCollection.cpp" "src/DeCruncher/Version.cpp")

target_include_directories(DeCruncher
	PUBLIC
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/>
		$<INSTALL_INTERFACE:src/>
)

add_subdirectory(Test)