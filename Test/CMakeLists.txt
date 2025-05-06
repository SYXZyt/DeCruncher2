cmake_minimum_required(VERSION 3.8)
set(CMAKE_CXX_STANDARD 17)

project("DeCruncher")

add_executable(DeCruncherTest main.cpp)

target_link_libraries(DeCruncherTest
	PRIVATE
		DeCruncher
)

target_include_directories(DeCruncherTest
	PRIVATE
		$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/>
		$<INSTALL_INTERFACE:src/>
)