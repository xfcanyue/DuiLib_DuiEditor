-- Standalone Windows consumer. No includes of the source project and no
-- add_deps: missing installed headers or link inputs must break this test.
set_project("DuiLibSDKConsumer")
add_rules("mode.debug", "mode.release")
option("lite")
    set_default(false)
    set_showmenu(true)
    set_description("Consume the SDK built with both ATL options disabled")
option_end()

local sdk = path.absolute("../../build/sdk", os.scriptdir())
target("sdk_smoke")
    set_kind("binary")
    set_targetdir("build/$(arch)/$(mode)/$(kind)")
    set_languages("cxx17")
    add_files("../smoke.cpp")
    add_includedirs(path.join(sdk, "include"))
    add_linkdirs(path.join(sdk, "lib"))
    add_links("DuiLib")
    add_defines("WIN32", "WINDOWS", "UNICODE", "_UNICODE")
    if has_config("lite") then
        add_defines("DUILIB_NO_IMAGEBOXEX", "DUILIB_NO_ACTIVEX")
    end
    if is_config("kind", "shared") then
        add_runenvs("PATH", path.join(sdk, "bin"))
    else
        add_defines("UILIB_STATIC")
        add_links("pugixml")
        add_syslinks("user32", "gdi32", "gdiplus", "comctl32", "ole32", "oleaut32",
                     "imm32", "winmm", "version", "uxtheme", "advapi32", "shell32")
    end
target_end()
