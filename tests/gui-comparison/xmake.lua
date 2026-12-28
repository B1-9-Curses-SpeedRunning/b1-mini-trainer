set_project("gui-comparison")
set_allowedarchs("windows|x64")
add_rules("mode.release")
set_defaultmode("release")
set_languages("c++20")
set_encodings("utf-8")
set_exceptions("cxx")
set_runtimes("MT")
add_defines("UNICODE", "_UNICODE")

local deps = path.absolute("../../build/gui-comparison")
local soui = deps .. "/soui-4.7.0.1"
local build = deps .. "/soui-build"
option("slint_variant")
    set_default("official")
    set_values("official", "software", "static", "femtovg")
    set_showmenu(true)
option_end()

local variant = get_config("slint_variant") or "official"
local compiler = deps .. "/slint/bin/slint-compiler.exe"
local sdk = variant == "official" and deps .. "/slint"
            or path.absolute("../../build/slint-minimal/" .. variant .. "/sdk")

package("slint-sdk")
    on_fetch(function ()
        if os.isfile(sdk .. "/lib/slint_cpp.lib") then
            local result = {includedirs = {sdk .. "/include/slint"}, linkdirs = {sdk .. "/lib"}, links = {"slint_cpp"}}
            if variant == "static" then
                result.syslinks = {"ntdll", "userenv", "ws2_32", "dbghelp", "synchronization", "imm32"}
            end
            return result
        end
    end)
package_end()
add_requires("slint-sdk", {system = true})

rule("slint.cpp")
    set_extensions(".slint")
    before_buildcmd_file(function (target, batchcmds, sourcefile)
        local header = path.join(target:autogendir(), "panel.h")
        batchcmds:mkdir(target:autogendir())
        batchcmds:vrunv(compiler, {"-f", "cpp", "--style", "fluent", "--edition", "1.19", sourcefile, "-o", header})
        batchcmds:add_depfiles(sourcefile, compiler)
        batchcmds:set_depmtime(os.mtime(header))
        batchcmds:set_depcache(target:dependfile(header))
    end)

target("slint-poc")
    add_rules("win.sdk.application", "slint.cpp")
    add_packages("slint-sdk")
    add_files("slint/main.cpp", "slint/main.slint")
    add_defines("NOMINMAX")
    if variant == "femtovg" then
        add_defines("POC_FEMTOVG")
    end
    add_cxxflags("/bigobj")
    on_load(function (target)
        target:add("includedirs", target:autogendir())
    end)
    after_build(function (target)
        if variant ~= "static" then
            os.cp(sdk .. "/lib/slint_cpp.dll", target:targetdir())
            if variant ~= "official" then
                local vc = target:toolchain("msvc"):config("vcvars")
                os.cp(path.join(vc.VCToolsRedistDir, "x64/Microsoft.VC142.CRT/vcruntime140.dll"), target:targetdir())
            end
        end
    end)

target("soui4-poc")
    add_rules("win.sdk.application")
    add_files("soui4/main.cpp", "soui4/main.rc")
    add_includedirs(build .. "/config", soui .. "/SOUI/include", soui .. "/utilities/include",
                    soui .. "/components", soui .. "/soui-sys-resource", "soui4")
    add_linkdirs(build .. "/bin/Release")
    add_links("soui4", "utilities4", "render-gdi", "imgdecoder-wic")
    add_syslinks("imm32", "msimg32", "gdiplus", "comctl32", "shlwapi", "usp10")
    before_build(function ()
        if not os.isfile(build .. "/CMakeCache.txt") then
            os.vrunv("cmake", {"-S", soui, "-B", build, "-G", "Visual Studio 16 2019", "-A", "x64",
                "-DCMAKE_POLICY_VERSION_MINIMUM=3.5", "-DOUTPATH_WITHOUT_TYPE=ON", "-DXP_TOOLSET=OFF",
                "-DSHARED_CRT=OFF", "-DENABLE_SOUI_CORE_LIB=ON", "-DENABLE_SOUI_COM_LIB=ON"})
        end
        os.vrunv("cmake", {"--build", build, "--config", "Release", "--target",
                           "soui4", "utilities4", "render-gdi", "imgdecoder-wic"})
    end)
