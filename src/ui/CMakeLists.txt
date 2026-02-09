file(GLOB_RECURSE UI_SOURCES
    "*.cpp"
)

file(GLOB_RECURSE UI_HEADERS
    "*.hpp"
)

add_library(ui_lib STATIC
    ${UI_SOURCES}
    ${UI_HEADERS}
    main_page.ui
)

target_link_libraries(ui_lib PUBLIC Qt6::Widgets ${OpenCV_LIBS} core_lib)
