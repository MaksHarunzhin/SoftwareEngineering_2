cmake_minimum_required(VERSION 3.12...3.31)
project(EPIC_System CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(DownloadUserver)

find_package(userver COMPONENTS core QUIET)
if(NOT userver_FOUND)
  # Tries TRY_DIR first, falls back to downloading userver from GitHub using CPM.
  download_userver(TRY_DIR third_party/userver VERSION 2.8)
endif()

userver_setup_environment()


# Common sources
add_library(${PROJECT_NAME}_objs OBJECT
    src/DTO.hpp
    src/Storage.hpp
    src/Storage.cpp
    src/JsonHelper.hpp
    src/JsonHelper.cpp
    src/AuthHelper.hpp
    src/UserService/AuthHandlers.hpp
    src/UserService/AuthHandlers.cpp
    src/UserService/UserHandlers.hpp
    src/UserService/UserHandlers.cpp
    src/PatientService/PatientHandlers.hpp
    src/PatientService/PatientHandlers.cpp
    src/RecordsService/RecordHandlers.hpp
    src/RecordsService/RecordHandlers.cpp
)
target_link_libraries(${PROJECT_NAME}_objs PUBLIC userver::core)


# The Service
add_executable(${PROJECT_NAME} src/main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_objs)


# Unit Tests
add_executable(${PROJECT_NAME}_unittest
    src/UserService/UnitTests.cpp
    src/PatientService/UnitTests.cpp
    src/RecordsService/UnitTests.cpp
)
target_link_libraries(${PROJECT_NAME}_unittest PRIVATE ${PROJECT_NAME}_objs userver::utest)
add_google_tests(${PROJECT_NAME}_unittest)


