cmake_minimum_required(VERSION 3.21)

project(DarkAngelGymManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(SQLite3 REQUIRED)

add_executable(DarkAngelGymGUI
    gui/main.cpp
    gui/MainWindow.cpp
    gui/MainWindow.h

    src/Exercise.cpp
    src/ExerciseMedia.cpp
    src/DatabaseManager.cpp
)

target_include_directories(DarkAngelGymGUI PRIVATE
    include
)

target_link_libraries(DarkAngelGymGUI PRIVATE
    Qt6::Widgets
    SQLite::SQLite3
)
