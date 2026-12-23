cmake_minimum_required(VERSION 4.4)
project(ChicagolandTransit LANGUAGES C CXX)



set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # for clangd

include(FetchContent)

FetchContent_Declare(sqlitecpp
    GIT_REPOSITORY https://github.com/SRombauts/SQLiteCpp.git
    GIT_TAG 3.4.0
    GIT_SHALLOW TRUE)

set(SQLITECPP_INTERNAL_SQLITE ON CACHE BOOL "" FORCE)
set(SQLITE_ENABLE_RTREE ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(sqlitecpp)

FetchContent_Declare(
  csv  
  GIT_REPOSITORY https://github.com/vincentlaucsb/csv-parser.git
  GIT_SHALLOW TRUE 
  GIT_TAG 2.2.1
) 

FetchContent_MakeAvailable(csv)

# add_executable(loadStopsAndTransfers src/loadStopsAndTransfers.cpp)
# add_executable(cleanMetraData src/cleanMetraData.cpp)
# add_executable(addEverythingElse src/addEverythingElse.cpp)

add_executable(CGTFSCSU src/CGTFSCSU.cpp)

# target_link_libraries(loadStopsAndTransfers PRIVATE SQLiteCpp csv)
# target_include_directories(loadStopsAndTransfers PRIVATE src include csv)
# target_link_libraries(addEverythingElse PRIVATE SQLiteCpp csv)
# target_include_directories(addEverythingElse PRIVATE src include csv)
target_link_libraries(CGTFSCSU PRIVATE SQLiteCpp csv)
target_include_directories(CGTFSCSU PRIVATE src include csv)
# target_sources(loadStopsAndTransfers PRIVATE
#     src/renderer.cpp
#     src/database.cpp
#     src/map.cpp)