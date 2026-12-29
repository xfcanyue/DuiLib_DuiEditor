-- Compatibility entry point. Source selection and dependencies live in one place.
if os.projectdir() == os.scriptdir() then
    set_project("DuiLib")
    add_rules("mode.debug", "mode.release")
end
includes("../xmake.lua")
