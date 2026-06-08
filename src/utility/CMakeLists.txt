add_library(Utility STATIC
    ${CMAKE_CURRENT_SOURCE_DIR}/texture_from_file.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/benchmarker/benchmarker.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/benchmarker/shader_benchmarker.cpp
)

target_include_directories(Utility PUBLIC
    ${GLFW_INCLUDE_DIRS}
    ${CMAKE_SOURCE_DIR}/lib
    ${CMAKE_SOURCE_DIR}/inc
    ${CMAKE_SOURCE_DIR}/inc/utility
)
