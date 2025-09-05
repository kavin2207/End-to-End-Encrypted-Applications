cmake_minimum_required(VERSION 3.10)
project(EndToEndEncryptedMessenger)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Find dependencies
find_package(PkgConfig REQUIRED)
find_package(nlohmann_json REQUIRED)

pkg_check_modules(SODIUM REQUIRED libsodium)

include_directories(${SODIUM_INCLUDE_DIRS})
link_directories(${SODIUM_LIBRARY_DIRS})

# Core crypto library
add_library(crypto_core crypto_core.cpp)
target_include_directories(crypto_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(crypto_core PUBLIC ${SODIUM_LIBRARIES})

# Demo (simple local encrypt/decrypt)
add_executable(demo main.cpp)
target_link_libraries(demo PRIVATE crypto_core sodium)

# Server
add_executable(server server.cpp)
target_link_libraries(server PRIVATE crypto_core sodium nlohmann_json::nlohmann_json)

# Client
add_executable(client_app client.cpp)
target_link_libraries(client_app PRIVATE crypto_core sodium nlohmann_json::nlohmann_json)

# Key generator
add_executable(keygen keygen.cpp)
target_link_libraries(keygen PRIVATE crypto_core sodium nlohmann_json::nlohmann_json)
