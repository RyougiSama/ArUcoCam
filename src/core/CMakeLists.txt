file(GLOB_RECURSE CORE_SOURCES
    "*.cpp"
)

file(GLOB_RECURSE CORE_HEADERS
    "*.hpp"
)

add_library(core_lib STATIC
    ${CORE_SOURCES}
    ${CORE_HEADERS}
)

target_link_libraries(core_lib PUBLIC ${OpenCV_LIBS})
