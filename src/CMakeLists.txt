add_subdirectory(core)
add_subdirectory(ui)

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE core_lib ui_lib)
