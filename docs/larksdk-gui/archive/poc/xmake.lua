set_project("lark-probe")
add_rules("mode.release", "mode.debug")
for _, variant in ipairs({"shared", "static"}) do
    target("probe-" .. variant)
        add_rules("win.sdk.application")
        set_basename("probe")
        set_targetdir("../pkg-" .. variant)
        set_languages("c++20")
        set_encodings("utf-8")
        set_exceptions("cxx")
        set_runtimes("MD")
        add_defines("UNICODE", "_UNICODE", "_WINDOWS", "NOMINMAX", "_HAS_DEPRECATED_ALLOCATOR_MEMBERS=1", "_SILENCE_CXX17_OLD_ALLOCATOR_MEMBERS_DEPRECATION_WARNING")
        add_cxxflags("/sdl")
        add_files("probe.cpp")
        local sdk = "../" .. variant .. "/build/install"
        add_includedirs(sdk .. "/include", sdk .. "/include/lark-util", sdk .. "/include/lark-core", sdk .. "/include/lark-gui")
        add_linkdirs(sdk .. "/lib")
        add_links("larkgui", "larkcore", "larkutil")
        if variant == "static" then
            add_linkdirs("../static/build/lib/Release")
            add_links("fontconfig", "freetype", "libpng16_static", "libexpatMD", "zlib", "bz2", "brotlidec", "brotlicommon")
            add_syslinks("pathcch", "shlwapi", "user32", "gdi32", "shell32", "advapi32")
        end
end
