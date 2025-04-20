cmake_minimum_required(VERSION 3.5)
project(flappy-bird CXX)

add_executable(${PROJECT_NAME})
target_sources(${PROJECT_NAME} PRIVATE
    game_logic.cpp
    game_engine.cpp
    graphics.cpp
    utils.cpp
    main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE ncurses)

# Install rules
install(TARGETS ${PROJECT_NAME}
)
install(FILES assets/bird.txt
        DESTINATION ${CMAKE_INSTALL_PREFIX}/assets
)
install(FILES assets/pipe.txt
        DESTINATION ${CMAKE_INSTALL_PREFIX}/assets
)
install(FILES assets/pipe_inverted.txt
        DESTINATION ${CMAKE_INSTALL_PREFIX}/assets
)
