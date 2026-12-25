-- Standalone project, or includes(".../xmake.lua") from an application.
local standalone = os.projectdir() == os.scriptdir()
if standalone then
    set_project("DuiLib_DuiEditor")
    set_xmakever("2.8.3")
    add_rules("mode.debug", "mode.release")
    add_rules("plugin.compile_commands.autoupdate", {outputdir = "."})
end

-- Use xmake's built-in -k/--kind, not a second option named kind.
local kind = get_config("kind") or "static"
local xml = standalone and "pugixml" or "duilib_pugixml"

option("no_imageboxex")
    set_default(false)
    set_showmenu(true)
    set_description("Omit the ATL-based ImageBoxEx control")
option_end()
option("no_activex")
    set_default(false)
    set_showmenu(true)
    set_description("Omit the ATL-based Flash and WebBrowser controls")
option_end()

option("duilib_sdl_prefix")
    set_default("")
    set_showmenu(true)
    set_description("SDL3 + SDL3_ttf install prefix (include/ and lib/)")
option_end()

local function build_mode()
    if is_mode("debug") then
        set_symbols("debug")
        set_optimize("none")
    elseif is_mode("release") then
        set_optimize("faster")
    end
end

-- DuiLib uses ui_pugi, not the system pugixml ABI. Avoid host target collisions.
target(xml)
    set_kind("static")
    set_languages("cxx17")
    build_mode()
    add_files("DuiLib/Utils/pugixml/pugixml.cpp")
    if is_plat("windows") then
        add_defines("PUGIXML_WCHAR_MODE")
    else
        add_cxflags("-fPIC")
    end
target_end()

target("DuiLib")
    set_kind(kind)
    set_languages("cxx17")
    build_mode()
    add_deps(xml)
    add_defines("DUILIB_EXTERNAL_PUGIXML")
    add_includedirs("DuiLib", {public = true})
    add_headerfiles("DuiLib/(**.h)", "DuiLib/(**.tlh)", "DuiLib/(**.hpp)")
    remove_headerfiles("DuiLib/StdAfx.h")
    add_installfiles("LICENSE", "THIRD-PARTY-NOTICES.txt", "xmake说明.txt", {prefixdir = "share/duilib"})
    -- Private implementations are not public SDK headers.
    remove_headerfiles("DuiLib/Utils/pugixml/**.hpp", "DuiLib/Utils/nanosvg*.h", "DuiLib/Utils/stb_image*.h")
    -- NanoSVG/STB live in IRender.cpp only.
    add_files("DuiLib/*.cpp", "DuiLib/Control/*.cpp", "DuiLib/Core/*.cpp",
              "DuiLib/Layout/*.cpp", "DuiLib/Render/*.cpp", "DuiLib/Utils/*.cpp")
    remove_files("DuiLib/Utils/unzip.cpp", "DuiLib/Utils/UIDataExchange.cpp")
    if is_plat("windows") then
        remove_files("DuiLib/**/*Sdl.cpp", "DuiLib/**/*SDL.cpp")
        add_defines("WIN32", "WINDOWS", "UNICODE", "_UNICODE", {public = true})
        if kind == "static" then
            add_defines("UILIB_STATIC", {public = true})
        else
            add_defines("UILIB_EXPORTS")
        end
        add_syslinks("user32", "gdi32", "gdiplus", "comctl32", "ole32", "oleaut32",
                     "imm32", "winmm", "version", "uxtheme", "advapi32", "shell32",
                     {public = kind == "static"})
    else
        remove_files("DuiLib/**/*Win32.cpp", "DuiLib/Render/*_gdi.cpp", "DuiLib/Render/*_gdiplus.cpp")
        add_defines("DUILIB_SDL", {public = true})
        add_cxflags("-fPIC")
        local prefix = get_config("duilib_sdl_prefix") or ""
        if prefix ~= "" then
            add_includedirs(path.join(prefix, "include"))
            add_linkdirs(path.join(prefix, "lib"), {public = true})
        else
            -- Also allows cross-compiling static archives before the SDL SDK is linked.
            add_includedirs("3rd/SDL/include", "3rd/SDL_ttf/include")
        end
        add_syslinks("SDL3_ttf", "SDL3", {public = true})
        if is_plat("linux") then
            add_syslinks("X11", "pthread", "dl", {public = true})
        end
    end
    if not is_plat("windows") or has_config("no_imageboxex") then
        add_defines("DUILIB_NO_IMAGEBOXEX", {public = true})
        remove_files("DuiLib/Control/UIImageBoxEx.cpp")
    end
    if not is_plat("windows") or has_config("no_activex") then
        add_defines("DUILIB_NO_ACTIVEX", {public = true})
        remove_files("DuiLib/Control/UIFlash.cpp", "DuiLib/Control/UIWebBrowser.cpp")
    end
    on_load(function (target)
        assert(target:is_plat("windows", "linux", "macosx", "android"),
               "DuiLib supports Windows/MSVC, Linux, macOS and Android NDK")
        assert(target:is_static() or target:is_shared(), "DuiLib requires -k static or -k shared")
    end)
target_end()

if standalone then
    if not is_plat("android") then
        includes("tests")
    end
    if is_plat("windows") then
        includes("Demos/HiDPITest")
    elseif is_plat("linux", "macosx") then
        includes("Linux/gcc")
    end
end
