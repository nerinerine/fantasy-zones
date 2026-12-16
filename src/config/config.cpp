#include "config_detail.hpp"

#include <filesystem>
#include <fstream>
#include <memory>

#include <yyjson.h>
#include <fmt/format.h>

constexpr size_t PRE_RESERVE_SIZE = 64;

namespace {
void configRectFWith(RectF *const hit_rect, yyjson_val *config_item) {
    if (!yyjson_is_obj(config_item)) {
        return;
    }
    // 一些模板代码
    yyjson_val *key{}, *val{};
    // 获取迭代器
    yyjson_obj_iter iter = yyjson_obj_iter_with(config_item);

    // 从迭代器中取出key（并迭代到下一位）
    while ((key = yyjson_obj_iter_next(&iter))) [[likely]] {
        // 通过key取出val
        val = yyjson_obj_iter_get_val(key);
        if (!yyjson_is_num(val)) {
            continue;
        }

        // 真正实现逻辑的部分
        std::string_view key_view{ yyjson_get_str(key), yyjson_get_len(key) };

        if (key_view == "x") {
            hit_rect->X = static_cast<REAL>(yyjson_get_num(val));
        } else if (key_view == "y") {
            hit_rect->Y = static_cast<REAL>(yyjson_get_num(val));
        } else if (key_view == "w") {
            hit_rect->Width = static_cast<REAL>(yyjson_get_num(val));
        } else if (key_view == "h") {
            hit_rect->Height = static_cast<REAL>(yyjson_get_num(val));
        }
    }
}

GridItem genGridWith(yyjson_val *const config_item) {
    // 一些模板代码
    yyjson_val *key{}, *val{};
    RectF rect;
    yyjson_obj_iter iter = yyjson_obj_iter_with(config_item);
    while ((key = yyjson_obj_iter_next(&iter))) [[likely]] {
        val = yyjson_obj_iter_get_val(key);
        std::string_view key_view{ yyjson_get_str(key), yyjson_get_len(key) };

        // 真正实现逻辑的部分
        if (key_view == "hitRect") {
            configRectFWith(&rect, val);
        }
    }
    return GridItem{ rect };
}

#include "../helper/unique_deleter/import.hpp"
UNIQUE_DELETER(YYjsonDeleter, yyjson_doc_free)
#include "../helper/unique_deleter/undef.hpp"

} // namespace

auto loadConfig(const std::wstring_view path) -> ConfigHandle {
    GridList grids{};
    grids.reserve(PRE_RESERVE_SIZE);
    std::error_code ec{};
    auto full_path = std::filesystem::canonical(path, ec);

    if (ec) [[unlikely]] {
        fmt::println(stderr, "can't resolve config path");
        return {};
    }

    std::ifstream ifs{ full_path, std::ios::binary }; // MSVC STL 直接支持宽路径

    if (!ifs) [[unlikely]] {
        fmt::println(stderr, "can't open config file");
        return {};
    }

    const std::string json_text{ std::istreambuf_iterator<char>{ ifs },
                                 std::istreambuf_iterator<char>{} };

    auto config_doc = std::unique_ptr<yyjson_doc, YYjsonDeleter>(
        yyjson_read(json_text.data(), json_text.size(), YYJSON_READ_NOFLAG),
        {});

    if (!config_doc) [[unlikely]] {
        fmt::println(stderr, "can't parse config");
        return {};
    }

    yyjson_val *root_array = yyjson_doc_get_root(config_doc.get());

    if (!yyjson_is_arr(root_array)) [[unlikely]] {
        fmt::println(stderr, "config root must be an array");
        return {};
    }

    yyjson_arr_iter iter = yyjson_arr_iter_with(root_array);

    yyjson_val *config_item{};
    while ((config_item = yyjson_arr_iter_next(&iter))) [[likely]] {
        grids.emplace_back(genGridWith(config_item));
    }
    grids.shrink_to_fit();
    return ConfigHandle(new Config{ std::move(grids) }, {});
}

auto unwrapConfig(const Config &conf) -> const GridList & {
    return conf.val;
}
auto unwrapConfig(Config &conf) -> GridList & {
    return conf.val;
}

// 有点不优雅...
// 但是就好像史掉在了地上
// 只要用餐巾纸裹住就可以捡起来一样
// 这点小小的妥协只要被包裹在封装中
// 就没有问题吧...大概
void ConfigDeleter::operator()(Config *cfg) noexcept {
    // NOLINTNEXTLINE
    delete cfg;
}