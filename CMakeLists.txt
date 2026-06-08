cmake_minimum_required(VERSION 4.1.2)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 23)


project(magisterka)

find_package(glm CONFIG REQUIRED)

add_subdirectory(lib/assimp)

add_subdirectory(src/core)
add_subdirectory(src/ui)
add_subdirectory(src/water)
add_subdirectory(src/utility)
add_subdirectory(lib)


add_executable(magisterka
    src/glad.c
    src/main.cpp
)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall 
    -Wextra 
    -Werror 
    -Wno-unused-parameter
    -g)



target_link_options(${PROJECT_NAME} PUBLIC "SHELL:-Wl,-no-as-needed -lglfw" )
target_link_libraries(magisterka PRIVATE

    -Wl,--start-group
    UI
    Core
    Water
    -Wl,--end-group
    Utility
    ImGui
    glm::glm
    ${GLFW_LIBRARIES}
)

target_include_directories(magisterka PRIVATE
    inc
)
