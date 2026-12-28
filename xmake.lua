set_project("b1-mini-trainer")
set_version("0.4.0")
add_rules("mode.debug", "mode.release")
set_defaultmode("release")
set_allowedarchs("windows|x64")
set_encodings("utf-8")
set_exceptions("cxx")
set_languages("c++20")
set_runtimes("MT")
includes("thirdparty/slint", "rules/slint.lua")
add_requires("slint 1.19.1", {system = false, configs = {shared = false, runtimes = "MT"}})

target("b1-mini-trainer")
    add_rules("win.sdk.application", "slint.cpp")
    add_packages("slint")
    add_defines("_WINDOWS", "UNICODE", "_UNICODE", "NOMINMAX")
    add_cxxflags("/sdl", "/bigobj")
    add_mrcflags("-c65001", {force = true})
    add_includedirs("src")
    add_headerfiles("src/*.h")
    add_files("src/*.cpp", "src/*.rc", "src/trainer-ui.slint")
    add_syslinks("comctl32", "shell32")

    add_tests("incremental", {runargs = {"incremental"}})
    -- The original and Slint clients share a single-instance mutex.
    add_tests("client", {runargs = {"regression", "compatibility", "gui"}})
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
