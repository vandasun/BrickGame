cmake_minimum_required(VERSION 3.5)
project(SimpleQtApp)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

link_directories(${CMAKE_SOURCE_DIR}/build/lib)

add_executable(Snake_GUI GUI_controller.cc ./gui/desktop/GUI_frontend.h ./gui/desktop/GUI_frontend.cc)
add_executable(Tetris_GUI GUI_controller.cc ./gui/desktop/GUI_frontend.h ./gui/desktop/GUI_frontend.cc)

target_link_libraries(Tetris_GUI PRIVATE 
    Qt6::Widgets
    tetris
)

target_link_libraries(Snake_GUI PRIVATE 
    Qt6::Widgets
    snake
)