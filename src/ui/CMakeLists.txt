file(GLOB_RECURSE CORE_SOURCES
    "*.cpp"
)

file(GLOB_RECURSE CORE_HEADERS
    "*.hpp"
)

add_library(ui_lib STATIC
    ${CORE_SOURCES}
    ${CORE_HEADERS}
    main_page.ui
)

target_link_libraries(ui_lib PUBLIC Qt6::Widgets)
