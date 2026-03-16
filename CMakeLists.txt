cmake_minimum_required(VERSION 3.16)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

project(selfudf LANGUAGES C)

set(SOURCES main.c)

add_executable(selfudf ${SOURCES}
    storage.h
    crypto.h
    crypto.c
    logger.h
    logger.c
    auth.h
    auth.c
    cli.h
    cli.c
    storage.c)

include(GNUInstallDirs)
install(TARGETS selfudf
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
