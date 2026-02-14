cmake_minimum_required(VERSION 3.10)
project(FileStorageAPI)

set(CMAKE_CXX_STANDARD 17)
set (CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    crow
    GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
    GIT_TAG v1.0+5
)
FetchContent_MakeAvailable(crow)

find_package(Boost REQUIRED COMPONENTS system filesystem)

add_executable(file_storage_api
src/main.cpp)

target_include_directories(file_storage_api PRIVATE
${CMAKE_SOURCE_DIR}/include
${BOOST_INCLUDE_DIRS}
)

target_link_libraries(file_storage_api
Crow::Crow
${Boost_LIBRARIES}
ssl
crypto 
pthread
)