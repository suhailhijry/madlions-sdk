add_rules("mode.debug", "mode.release")

set_policy("build.intermediate_directory", false)

target("madlions-sdk")
    set_toolchains("clang")
    set_kind("binary")
    add_files("src/*.cpp")
    set_languages("c++23")

    add_includedirs("inc")
    add_includedirs("lib/x64")

    add_linkdirs("lib/x64")

    add_links("hidapi")
    add_links("rtmidi")

    if is_plat("windows") then
        add_syslinks("setupapi")
        add_syslinks("winmm")
    end

    after_build(function (target)
        import("core.base.option")
        local buildir = target:targetdir()
        os.cp("lib/x64/hidapi.dll", buildir)
        os.cp("lib/x64/rtmidi.dll", buildir)
    end)