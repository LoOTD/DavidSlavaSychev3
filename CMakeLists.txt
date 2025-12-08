cmake_minimum_required(VERSION 3.10)
project(MPI_Root_Finder)

set(CMAKE_CXX_STANDARD 11)

find_package(MPI REQUIRED)

# Основной исполняемый файл
add_executable(mpi_root_finder main.cpp test.cpp)
target_link_libraries(mpi_root_finder MPI::MPI_CXX)

# Убедимся, что заголовки MPI доступны
target_include_directories(mpi_root_finder PRIVATE ${MPI_CXX_INCLUDE_DIRS})