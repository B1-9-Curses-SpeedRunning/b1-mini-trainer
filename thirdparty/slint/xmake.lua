local function archive(name, url)
    local cached = path.join(os.projectdir(), "build/gui-comparison", name)
    return os.isfile(cached) and cached or url
end

package("slint")
    set_homepage("https://slint.dev")
    set_license("LicenseRef-Slint-Royalty-free-2.0")
    add_urls(archive("slint-1.19.1.tar.gz", "https://github.com/slint-ui/slint/archive/refs/tags/v$(version).tar.gz"))
    add_versions("1.19.1", "9c921f375de12fcf8647ddf076cf13af579b5cff61db5800e378cbedea9bff19")
    add_resources("1.19.1", "corrosion", archive("corrosion-0.6.1.tar.gz", "https://github.com/corrosion-rs/corrosion/archive/refs/tags/v0.6.1.tar.gz"),
                  "e9e95b1ee2bad52681f347993fb1a5af5cce458c5ce8a2636c9e476e4babf8e3")
    add_resources("1.19.1", "compiler", archive("slint-compiler-Windows-AMD64.tar.gz", "https://github.com/slint-ui/slint/releases/download/v1.19.1/slint-compiler-Windows-AMD64.tar.gz"),
                  "3f6e53baf675216e6f801b481014e1da6673bc66da706f373615992388361591")
    add_configs("shared", {description = "Static runtime only", default = false, type = "boolean", readonly = true})
    add_configs("software", {description = "Winit software renderer only", default = true, type = "boolean", readonly = true})
    add_deps("cmake >=3.21", {host = true, private = true})
    on_load(function (package)
        import("lib.detect.find_tool")
        import("core.base.semver")
        local rust = find_tool("rustc", {version = true})
        if not rust or not find_tool("cargo") then
            package:add("deps", "rust >=1.95", {host = true, private = true})
        else
            assert(rust.version and semver.compare(rust.version, "1.95.0") >= 0, "Slint requires Rust >= 1.95")
        end
    end)
    add_includedirs("include/slint")
    add_links("slint_cpp")
    add_syslinks("ntdll", "userenv", "ws2_32", "dbghelp", "synchronization", "imm32")

    on_install("windows|x64", function (package)
        import("package.tools.cmake")
        local compiler = assert(os.files(path.join(package:resourcedir("compiler"), "**slint-compiler.exe"))[1])
        assert(os.iorunv(compiler, {"--version"}):trim() == "slint-compiler " .. package:version_str())
        os.cp(compiler, package:installdir("bin"))
        local share = package:installdir("share/slint")
        os.cp("LICENSES/LicenseRef-Slint-Royalty-free-2.0.md", share)
        local corrosion = path.join(package:resourcedir("corrosion"), "corrosion-0.6.1")
        local envs = cmake.buildenvs(package)
        envs.CARGO_PROFILE_RELEASE_OPT_LEVEL = "s"
        envs.CARGO_PROFILE_RELEASE_LTO = "fat"
        envs.CARGO_PROFILE_RELEASE_CODEGEN_UNITS = "1"
        envs.CARGO_PROFILE_RELEASE_STRIP = "symbols"
        envs.CARGO_TARGET_X86_64_PC_WINDOWS_MSVC_RUSTFLAGS = "-Ctarget-feature=+crt-static"
        os.cd("api/cpp")
        cmake.install(package, {
            "-DFETCHCONTENT_SOURCE_DIR_CORROSION:PATH=" .. corrosion:gsub("\\", "/"),
            "-DBUILD_SHARED_LIBS=OFF", "-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded",
            "-DSLINT_LIBRARY_CARGO_FLAGS=--locked", "-DSLINT_FEATURE_COMPILER=OFF",
            "-DSLINT_FEATURE_BACKEND_WINIT=ON", "-DSLINT_FEATURE_RENDERER_SOFTWARE=ON",
            "-DSLINT_FEATURE_ACCESSIBILITY=ON", "-DSLINT_FEATURE_INTERPRETER=OFF",
            "-DSLINT_FEATURE_RENDERER_FEMTOVG=OFF", "-DSLINT_FEATURE_RENDERER_SKIA=OFF",
            "-DSLINT_FEATURE_BACKEND_LINUXKMS_LIBINPUT=OFF", "-DSLINT_FEATURE_SYSTEM_TRAY=OFF",
            "-DSLINT_FEATURE_TESTING=OFF"
        }, {envs = envs, cmake_build = true})

        -- Keep the target crate list for notices before xmake clears the Cargo build tree.
        local crates = {}
        for _, file in ipairs(os.files("**.d")) do
            if file:find("x86_64-pc-windows-msvc", 1, true) then
                local name = io.readfile(file):gsub("\\", "/"):match("registry/src/[^/]+/([^/]+)/")
                if name then crates[name] = true end
            end
        end
        local names = table.keys(crates)
        table.sort(names)
        io.writefile(path.join(share, "crates.txt"), table.concat(names, "\n"))
    end)
    on_test(function (package)
        assert(os.isfile(path.join(package:installdir(), "bin/slint-compiler.exe")))
        assert(os.isfile(path.join(package:installdir(), "lib/slint_cpp.lib")))
    end)
package_end()
