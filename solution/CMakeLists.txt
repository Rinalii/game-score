cmake_minimum_required(VERSION 3.11)

project(game_server CXX)
set(CMAKE_CXX_STANDARD 20)

include(${CMAKE_BINARY_DIR}/conanbuildinfo.cmake)
#conan_basic_setup()
conan_basic_setup(TARGETS)

find_package(Boost 1.78.0 REQUIRED)
if(Boost_FOUND)
  include_directories(${Boost_INCLUDE_DIRS})
endif()

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

add_executable(game_server
	src/main.cpp
	src/http_server.cpp
	src/http_server.h
	src/sdk.h
	src/domain_model/model_env.h
	src/domain_model/model_env.cpp
	src/domain_model/model_game.h
	src/domain_model/model_game.cpp
	src/domain_model/tagged.h
	src/boost_json.cpp
	src/json_loader.h
	src/json_loader.cpp
	src/http_handler/request_handler.cpp
	src/http_handler/request_handler.h
	src/application_model/model_app.h
	src/application_model/model_app.cpp
	src/http_handler/api_handler.h
	src/http_handler/api_handler.cpp
	src/application_model/game_server.h
	src/command_line.h
	src/ticker.h
)
target_include_directories(game_server PRIVATE CONAN_PKG::boost)
target_link_libraries(game_server PRIVATE Threads::Threads CONAN_PKG::boost)
