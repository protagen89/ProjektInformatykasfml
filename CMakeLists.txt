cmake_minimum_required(VERSION 3.10)

project(MojaGraSFML)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

find_package(SFML 3.0 COMPONENTS Graphics Window System REQUIRED)

add_executable(MojaGra 
    main.cpp 
    Game.cpp 
    Paletka.cpp 
    Pilka.cpp 
    Stone.cpp
)

target_link_libraries(MojaGra PRIVATE SFML::Graphics SFML::Window SFML::System)