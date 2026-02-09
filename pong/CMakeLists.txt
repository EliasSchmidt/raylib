cmake_minimum_required(VERSION 3.10)
project(Pong C)

# 1. Standard C Flags setzen
set(CMAKE_C_STANDARD 99)

# 2. Suche nach raylib (plattformunabhängig)
find_package(raylib QUIET)

add_executable(pong main.c)

if(raylib_FOUND)
    target_link_libraries(pong raylib)
else()
    find_library(RAYLIB_LIB raylib)
    
  #TODO windows und apple funktionieren noch nicht sicher
    if(APPLE)
        target_link_libraries(pong ${RAYLIB_LIB} "-framework IOKit" "-framework Cocoa" "-framework OpenGL")
    elseif(WIN32)
        target_link_libraries(pong ${RAYLIB_LIB} opengl32 gdi32 winmm)
    else()
        target_link_libraries(pong ${RAYLIB_LIB} GL m pthread dl rt X11)
    endif()
endif()
