local standalone = os.projectdir() == os.scriptdir()
if standalone then
    set_project("TestDuiLib")
    add_rules("mode.debug", "mode.release")
    includes("../../xmake.lua")
end

if is_plat("linux", "macosx") then
    target("TestDuiLib")
        set_default(standalone)
        set_kind("binary")
        set_languages("cxx17")
        add_deps("DuiLib")
        add_files("main.cpp", "App.cpp", "MainFrame.cpp")
        after_build(function (target)
            os.cp(path.join(target:scriptdir(), "skin"), target:targetdir())
        end)
    target_end()
end
