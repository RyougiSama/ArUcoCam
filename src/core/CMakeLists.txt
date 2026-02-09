file(GLOB_RECURSE CORE_SOURCES
    "*.cpp"
    "prep_methods/*.cpp"
)

file(GLOB_RECURSE CORE_HEADERS
    "*.hpp"
    "prep_methods/*.hpp"
)

add_library(core_lib STATIC
    ${CORE_SOURCES}
    ${CORE_HEADERS}
)

target_include_directories(core_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(core_lib PUBLIC ${OpenCV_LIBS})
