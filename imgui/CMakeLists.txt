add_library(imgui_raylib STATIC
        imgui.cpp
        imgui_draw.cpp
        imgui_widgets.cpp
        imgui_tables.cpp
        imgui_demo.cpp
        rlImGui.cpp
        imstb_rectpack.h
        imstb_textedit.h
        imstb_truetype.h
        imgui_impl_raylib.h
        extras/FA6FreeSolidFontData.h
        extras/IconsFontAwesome6.h
)

target_include_directories(imgui_raylib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(imgui_raylib PUBLIC raylib)