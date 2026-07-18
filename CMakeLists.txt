cmake_minimum_required(VERSION 3.20)
project(LO21_A25_1_ C)

set(CMAKE_C_STANDARD 11)

# Configure search directory for local SDL2
set(SDL2_DIR "${CMAKE_SOURCE_DIR}/SDL2-2.30.5/x86_64-w64-mingw32/lib/cmake/SDL2")
find_package(SDL2 REQUIRED)
include_directories("${CMAKE_SOURCE_DIR}/SDL2-2.30.5/x86_64-w64-mingw32/include")

# Source files list
set(SOURCES
        main.c
        hach.c
        moteur.c
        base_connaissances.c
        liste_chaine.c
        regle.c
        dependances.c
        gui.c
        app.c
)

add_executable(LO21_A25_1_ ${SOURCES})

# Link dynamic libraries in correct order (SDL2main first, then SDL2)
target_link_libraries(LO21_A25_1_ PRIVATE SDL2::SDL2main SDL2::SDL2)

# Auto-copy SDL2.dll to build directory
add_custom_command(TARGET LO21_A25_1_ POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/SDL2-2.30.5/x86_64-w64-mingw32/bin/SDL2.dll"
        $<TARGET_FILE_DIR:LO21_A25_1_>)

# Unit Tests target (no SDL2 dependency)
set(TEST_SOURCES
        tests.c
        hach.c
        moteur.c
        base_connaissances.c
        liste_chaine.c
        regle.c
        dependances.c
)
add_executable(LO21_Tests ${TEST_SOURCES})
