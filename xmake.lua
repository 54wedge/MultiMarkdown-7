set_project("MultiMarkdown7")
set_version("7.0.0")
set_license("MIT")

set_symbols("none")
set_policy("check.auto_ignore_flags", false)
set_policy("check.auto_map_flags", false)

set_targetdir("./buildx/")
set_objectdir("./buildx/")

if is_plat("macosx") then
    if is_arch("x86_64") then
        set_toolchains("clang", {bin = "/usr/local/opt/llvm/bin"})
        add_linkdirs("/usr/local/lib")
        add_includedirs("/usr/local/include")
    elseif is_arch("arm64") then
        set_toolchains("clang", {bin = "/opt/homebrew/opt/llvm/bin"})
        add_linkdirs("/opt/homebrew/lib/")
        add_includedirs("/opt/homebrew/include/")
    end
end

set_languages("c17", "c++17")
add_cxflags("-g")
add_cxflags("-Wall", "-Wformat", "-Wextra", "-Wpedantic", "-Wno-unused")

-- Project metadata (change here when upstream updates)
local MMD_NAME    = "libMultiMarkdown7"
local MMD_VERSION = "7.0.0"
local MMD_COPYRIGHT = "Copyright (c) 2024-2026 Fletcher T. Penney."

-- ============================================================
-- version.h generation
-- ============================================================

rule("gen_version_h")
    before_build(function (target)
        import("core.project.config")
        local vh = path.join(config.builddir(), "version.h")
        if os.isfile(vh) then return end
        local f = io.open(vh, "w")
        if f then
            f:write(string.format([[
#ifndef FILE_LIBMULTIMARKDOWN7_H
#define FILE_LIBMULTIMARKDOWN7_H

#define LIBMULTIMARKDOWN7_NAME    "%s"
#define LIBMULTIMARKDOWN7_VERSION "%s"
#define LIBMULTIMARKDOWN7_COPYRIGHT "%s"

#endif
]], MMD_NAME, MMD_VERSION, MMD_COPYRIGHT))
            f:close()
            print("Generated: version.h")
        end
    end)

-- ============================================================
-- Step 1: Static library
-- ============================================================

target("MultiMarkdown7")
    set_kind("static")
    add_rules("gen_version_h")
    add_files("./src/*.c")
    remove_files("./src/_*.c")
    remove_files("./src/char_lookup.c")
    remove_files("./src/getopt.c")
    remove_files("./src/main.c")
    
    add_files("./src/export/*.c")
    add_files("./src/import/*.c")
    add_includedirs("src", "src/export", "src/import", "$(builddir)")
    add_cxflags("-Werror", "-Wno-implicit-fallthrough", "-Wno-unknown-warning-option")
    add_links("curl")

target("MMD7")
    set_targetdir("./")
    set_kind("binary")
    add_deps("MultiMarkdown7")
    add_includedirs("src", "$(builddir)")
    add_rules("gen_version_h")
    
    add_files("src/main.c")
    if is_plat("windows") then
        add_files("src/getopt.c")
    end

    add_cxflags("-Wno-sign-compare")
