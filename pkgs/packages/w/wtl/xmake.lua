package("wtl")
    set_kind("library", {headeronly = true})
    set_description("Windows Template Library")

    on_load(function (package)
        package:set("installdir", os.scriptdir())
    end)

    on_fetch(function (package)
        local result = {}
        result.includedirs = package:installdir("include")
        return result
    end)