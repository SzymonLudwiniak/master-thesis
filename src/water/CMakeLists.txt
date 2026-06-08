add_library(Water STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/water_renderer/water_renderer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/caustics/caustics_generator.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/caustics/pool_geometry_proxy/pool_geometry_proxy.cpp
)

target_include_directories(Water PUBLIC
    ${GLFW_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/lib
    ${CMAKE_SOURCE_DIR}/inc
    ${CMAKE_SOURCE_DIR}/inc/water
    ${CMAKE_SOURCE_DIR}/inc/core
)

target_link_libraries(Water PUBLIC
    assimp
)