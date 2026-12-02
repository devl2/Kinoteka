cmake_minimum_required(VERSION 3.16)
project(kinoteka LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(libpqxx CONFIG QUIET)
if(NOT libpqxx_FOUND)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)
    add_library(libpqxx::pqxx ALIAS PkgConfig::PQXX)
endif()

add_library(service STATIC src/service/MovieService.cpp)
target_include_directories(service PUBLIC src)

add_library(repository STATIC src/repository/MovieRepository.cpp)
target_include_directories(repository PUBLIC src)
target_link_libraries(repository PUBLIC service libpqxx::pqxx)

add_library(cli STATIC src/cli/ConsoleUI.cpp)
target_include_directories(cli PUBLIC src)
target_link_libraries(cli PUBLIC service)

add_executable(kinoteka src/main.cpp)
target_link_libraries(kinoteka PRIVATE cli service repository)