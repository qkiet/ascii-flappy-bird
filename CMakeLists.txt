cmake_minimum_required(VERSION 3.5)
project(flappy-bird CXX)

add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE main.cpp)
target_compile_options(${PROJECT_NAME} PRIVATE -DBOOST_LOG_DYN_LINK)
target_link_libraries(${PROJECT_NAME} PRIVATE ncurses)
