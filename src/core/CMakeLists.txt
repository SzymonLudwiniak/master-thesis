add_library(Core STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/configuration/configuration.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/shader/i_shader/i_shader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/shader/shader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/shader/compute_shader.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/shader/deferred_renderer/deferred_renderer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/window/window.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/engine/engine.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/camera/camera.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/timer/timer.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/model.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/model/mesh/mesh.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/light/light_source/light_source.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/light/light_manager/light_manager.cpp
)

target_include_directories(Core PUBLIC
    ${GLFW_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/lib
    ${CMAKE_SOURCE_DIR}/inc
    ${CMAKE_SOURCE_DIR}/inc/core
)

target_link_libraries(Core PUBLIC
    assimp
)