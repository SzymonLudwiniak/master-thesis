add_library(UI STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/center_cross/center_cross.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/menu_window/menu_window.cpp
)

target_include_directories(UI PUBLIC
    ${GLFW_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/lib
    ${CMAKE_SOURCE_DIR}/inc
    ${CMAKE_SOURCE_DIR}/inc/ui
    ${CMAKE_SOURCE_DIR}/inc/core
)
