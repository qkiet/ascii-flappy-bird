cmake_minimum_required(VERSION 3.16)
project(flappy-bird CXX)
include(ExternalProject)

# Incorporate ncurses into project
set(NCURSES_CONFIG --without-manpages)
set(CMAKE_C_FLAGS -DNCURSES_STATIC)
set(CMAKE_CXX_FLAGS -DNCURSES_STATIC)
if (MINGW)
    set(NCURSES_CONFIG ${NCURSES_CONFIG} 
        --without-cxx
        --without-ada
        --enable-warnings
        --enable-assertions
        --enable-exp-win32
        --enable-ext-funcs
        --disable-home-terminfo
        --disable-echo
        --disable-getcap
        --disable-hard-tabs
        --disable-leaks
        --disable-macros
        --disable-overwrite
        --enable-opaque-curses
        --enable-opaque-panel
        --enable-opaque-menu
        --enable-opaque-form
        --enable-database
        --enable-sp-funcs
        --enable-term-driver
        --enable-interop
        --disable-termcap
        --enable-database
        --with-progs
        --without-libtool
        --enable-pc-files
        --with-normal
        --without-debug
        --with-fallbacks=ms-terminal
    )
endif()
ExternalProject_Add(ncurses-lib
    GIT_REPOSITORY https://github.com/mirror/ncurses.git
    GIT_TAG 79b9071f2be20a24c7be031655a5638f6032f29f
    UPDATE_COMMAND touch <LOG_DIR>/ncurses-lib-update
    CONFIGURE_COMMAND <SOURCE_DIR>/configure --prefix=<INSTALL_DIR> ${NCURSES_CONFIG}
)
ExternalProject_Get_property(ncurses-lib INSTALL_DIR)
set(NCURSES_INSTALL_PREFIX  ${INSTALL_DIR})
set(NCURSES_INC_DIRS 
    ${NCURSES_INSTALL_PREFIX}/include
    ${NCURSES_INSTALL_PREFIX}/include/ncurses
)
set(NCURSES_LIB_DIR 
    ${NCURSES_INSTALL_PREFIX}/lib
)

add_executable(${PROJECT_NAME})
target_include_directories(${PROJECT_NAME} SYSTEM
    PRIVATE ${NCURSES_INC_DIRS}
)
target_link_directories(${PROJECT_NAME}
    PRIVATE ${NCURSES_LIB_DIR}
)
add_dependencies(${PROJECT_NAME} ncurses-lib)
target_sources(${PROJECT_NAME} PRIVATE
    game_logic.cpp
    game_engine.cpp
    graphics.cpp
    utils.cpp
    main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE ncurses)

target_link_options(${PROJECT_NAME} PRIVATE --static)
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
