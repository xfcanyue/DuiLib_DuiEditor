-- No private headers, explicit system libraries or ABI defines here: this is
-- also the consumer contract for projects using includes + add_deps.
target("duilib_smoke")
    set_kind("binary")
    set_default(false)
    set_languages("cxx17")
    add_deps("DuiLib")
    add_files("smoke.cpp")
    add_tests("default")
target_end()

-- Internal NanoSVG/STB entry points are not exported by the DLL.
if is_plat("windows") and not is_config("kind", "shared") then
    target("duilib_test")
        set_kind("binary")
        set_default(false)
        set_languages("cxx17")
        add_deps("DuiLib")
        add_files("test_main.cpp", "fixtures.rc")
        add_tests("default")
    target_end()
end
