add_rules("mode.debug", "mode.release")
-- 此处指定clang包以避免spdlog注入add_cxxflags("/utf-8")
add_requires("spdlog",{configs = {toolchains = "clang"}})
add_requires("yyjson",{configs = {toolchains = "clang"}})
add_requires("microsoft-gsl")
add_requires("libffi")

add_repositories("local-repo pkgs")
add_requires("wtl")

target("fantasy_zones")

    set_languages("c++latest")
    set_kind("binary")
    set_toolchains("clang")
    -- 去除程序运行时的命令行窗口
    add_rules("win.sdk.application")

    if is_mode("debug") then
        add_defines("DEBUG")
    else
        -- 启用链接时优化
        -- add_cxflags("-flto")
        -- add_ldflags("-flto")
        -- 加入一点优化参数
        add_cxflags("-mtune=generic")
        add_cxflags("-ffast-math")
        add_cxflags("-fomit-frame-pointer","-fmerge-all-constants")
        add_cxflags("-ffunction-sections","-fdata-sections")
        add_ldflags("-Wl,--gc-sections", "-s")
        -- 去除c++一些不太好用的特性
        add_cxxflags("-fno-rtti")
        add_cxflags("-fno-exceptions")
        -- 倾向于体积优化
        set_optimize("smallest")
    end

    -- 强制设置utf-8编码
    set_encodings("utf-8")
    add_defines("UNICODE","_UNICODE")

    add_packages("spdlog")
    add_packages("yyjson")
    add_packages("microsoft-gsl")
    add_packages("wtl")
    add_packages("libffi")

    add_headerfiles("src/**.hpp")
    add_files("src/**.cpp","src/**.rc")

    add_links("dwmapi")
