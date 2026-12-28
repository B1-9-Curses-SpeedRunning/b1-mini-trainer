rule("slint.cpp")
    set_extensions(".slint")
    on_load(function (target)
        target:add("includedirs", target:autogendir())
    end)
    before_build_file(function (target, source)
        import("core.project.depend")
        local compiler = path.join(target:pkg("slint"):installdir(), "bin/slint-compiler.exe")
        local header = path.join(target:autogendir(), path.basename(source) .. ".h")
        local depfile = header .. ".d"
        local args = {"-f", "cpp", "--edition", "1.19", "--style", "fluent", "--embed-resources", "embed-files",
                      "--depfile", depfile, path.absolute(source), "-o", header}
        local function inputs()
            local files = {compiler, "rules/slint.lua"}
            if os.isfile(depfile) then
                -- Slint 1.19 writes unescaped spaces. All inputs here have absolute Windows paths.
                local deps = io.readfile(depfile):trim():gsub(" (%a:[/\\])", "\n%1")
                for file in deps:gmatch("\n([^\n]+)") do
                    table.insert(files, file)
                end
            end
            return files
        end
        local opt = {dependfile = target:dependfile(header), files = inputs(), values = args,
                     changed = target:is_rebuilt() or not os.isfile(header) or not os.isfile(depfile)}
        depend.on_changed(function ()
            os.mkdir(target:autogendir())
            os.vrunv(compiler, args)
            opt.files = inputs()
        end, opt)
    end)
rule_end()
