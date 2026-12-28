set_project("b1-mini-trainer")
set_version("0.5.0")
add_rules("mode.debug", "mode.release")
set_defaultmode("release")
set_allowedarchs("windows|x64")
set_encodings("utf-8")
set_exceptions("cxx")
set_languages("c++20")
set_runtimes("MT")
includes("thirdparty/slint", "rules/slint.lua")

target("b1-mini-trainer")
    add_rules("win.sdk.application", "slint.cpp")
    add_packages("slint")
    add_defines("_WINDOWS", "UNICODE", "_UNICODE", "NOMINMAX")
    add_cxxflags("/sdl", "/bigobj")
    add_mrcflags("-c65001", {force = true})
    set_configdir("$(builddir)/generated")
    add_configfiles("src/version.h.in")
    add_includedirs("src", "$(builddir)/generated")
    add_headerfiles("src/*.h")
    add_files("src/*.cpp", "src/*.rc", "src/trainer-ui.slint")
    add_syslinks("comctl32")

    add_tests("incremental", {runargs = {"incremental"}})
    -- Compatibility runs the snapshot comparison first and reuses both recorder builds.
    add_tests("client", {runargs = {"compatibility", "gui"}})
    on_test(function (target, test)
        os.mkdir("build")
        for _, name in ipairs(test.runargs) do
            local args = {"tests/" .. name .. ".py"}
            if name == "gui" then
                table.insert(args, target:targetdir())
            end
            local code = os.execv("python", args, {try = true, setenvs = {B1_TEST_OUTPUT = "build/tests"}})
            if code ~= 0 then
                test.errors = args[1] .. " failed"
                return false
            end
        end
        return true
    end)
