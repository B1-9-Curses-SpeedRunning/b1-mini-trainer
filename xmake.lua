set_project("b1-mini-trainer")
set_version("0.4.0")
add_rules("mode.debug", "mode.release")
set_defaultmode("release")
set_allowedarchs("windows|x64")
set_encodings("utf-8")
set_exceptions("cxx")
set_runtimes(is_mode("debug") and "MDd" or "MD")
add_defines("_WINDOWS", "UNICODE", "_UNICODE", "NOMINMAX")
add_cxxflags("/sdl")
add_includedirs("src")

local mode = is_mode("debug") and "Debug" or "Release"
local sdk = "build/lark/" .. mode
local install = sdk .. "/build/install"

target("lark-view")
    set_kind("object")
    set_languages("c++14")
    add_includedirs(install .. "/include", install .. "/include/lark-util",
                    install .. "/include/lark-core", install .. "/include/lark-gui")
    add_files("src/gui/*.cpp")
    before_build(function ()
        assert(os.isfile(install .. "/include/lsdklibtype.h"), "Run scripts/prepare-sdk.ps1 first (see README.md)")
    end)

target("b1-mini-trainer")
    add_rules("win.sdk.application")
    set_languages("c++20")
    add_mrcflags("-c65001", {force = true})
    add_headerfiles("src/*.h")
    add_files("src/*.cpp", "src/*.rc")
    add_deps("lark-view")
    add_linkdirs(install .. "/lib", sdk .. "/build/lib/" .. mode)
    add_links("larkgui", "larkcore", "larkutil", "fontconfig", "freetype",
              "libpng16_static", "libexpatMD", "zlib", "bz2", "brotlidec", "brotlicommon")
    add_syslinks("pathcch", "shlwapi", "comctl32", "shell32")
    after_build(function (target)
        local out = target:targetdir()
        os.mkdir(out .. "/fonts", out .. "/assets")
        io.writefile(out .. "/lark.config", "SdkPath=")
        os.cp(sdk .. "/sdk/fonts.conf.win32.in", out .. "/fonts/fonts.conf")
        for _, name in ipairs({"glyphicons-16.png", "lark-logo.png"}) do
            os.cp(install .. "/assets/" .. name, out .. "/assets/" .. name)
        end
    end)
