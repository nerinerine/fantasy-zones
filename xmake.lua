add_rules("mode.debug", "mode.release")
-- 此处指定clang包以避免spdlog注入add_cxxflags("/utf-8")
add_requires("spdlog")
add_requires("yyjson")
add_requires("microsoft-gsl")
add_requires("libffi")

add_repositories("local-repo pkgs")
add_requires("wtl")

-- 不，这不能移除对msvc的依赖
-- set_toolchains("clang")

target("fantasy_zones")

    set_languages("c++latest")
    set_kind("binary")
    -- 去除程序运行时的命令行窗口
    add_rules("win.sdk.application")

    if is_mode("debug") then
        add_defines("DEBUG")
    else
        -- 启用链接时优化
        -- add_cxflags("-flto")
        -- add_ldflags("-flto")
        -- 加入一点优化参数
        set_fpmodels("fast")
        add_cxflags("/Oy")
        -- MSVC 没有合并所有常量的开关；/GF 合并字符串字面量，/Gy、/Gw 让函数和数据可被链接器折叠
        add_cxflags("/GF", "/Gy", "/Gw")
        -- 去除c++一些不太好用的特性
        add_cxxflags("/GR-")
        add_cxxflags("/EHsc")
        -- set_exceptions("no-cxx")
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
