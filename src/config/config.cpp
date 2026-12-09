#include "config_detail.hpp"

#include <filesystem>
#include <memory>

#include <yyjson.h>
#include <fmt/format.h>

constexpr size_t PRE_RESERVE_SIZE = 64;

namespace {
void configRectFWith(RectF *const hit_rect, yyjson_val *config_item) {
    // 一些模板代码
    yyjson_val *key{}, *val{};
    // 获取迭代器
    yyjson_obj_iter iter = yyjson_obj_iter_with(config_item);
    // 从迭代器中取出key（并迭代到下一位）
    while ((key = yyjson_obj_iter_next(&iter))) [[likely]] {
        // 通过key取出val
        val = yyjson_obj_iter_get_val(key);

        // 真正实现逻辑的部分
        switch (*yyjson_get_str(key)) {
        case *"x":
            hit_rect->X = static_cast<REAL>(yyjson_get_num(val));
            break;
        case *"y":
            hit_rect->Y = static_cast<REAL>(yyjson_get_num(val));
            break;
        case *"w":
            hit_rect->Width = static_cast<REAL>(yyjson_get_num(val));
            break;
        case *"h":
            hit_rect->Height = static_cast<REAL>(yyjson_get_num(val));
            break;
        default:
            break;
        }
    }
}

GridItem genGridWith(yyjson_val *const configItem) {
    // 一些模板代码
    yyjson_val *key{}, *val{};
    RectF rect;
    yyjson_obj_iter iter = yyjson_obj_iter_with(configItem);
    while ((key = yyjson_obj_iter_next(&iter))) [[likely]] {
        val = yyjson_obj_iter_get_val(key);
        std::string_view keyView{ yyjson_get_str(key), yyjson_get_len(key) };

        // 真正实现逻辑的部分
        if (keyView == "hitRect") {
            configRectFWith(&rect, val);
        }
    }
    return GridItem{ rect };
}

#include "../helper/unique_deleter/import.hpp"
UNIQUE_DELETER(YYjsonDeleter, yyjson_doc_free)
#include "../helper/unique_deleter/undef.hpp"

} // namespace

auto loadConfig(const std::string_view path) -> ConfigHandle {
    GridList grids{};
    grids.reserve(PRE_RESERVE_SIZE);

    if (!std::filesystem::exists(path)) [[unlikely]] {
        fmt::println(stderr, "config not exist");
        return {};
    }

    yyjson_read_err err{};

    auto configDoc = std::unique_ptr<yyjson_doc, YYjsonDeleter>(
        yyjson_read_file(std::filesystem::canonical(path).string().data(),
                         YYJSON_READ_NOFLAG,
                         nullptr,
                         &err),
        {});

    if (err.code != YYJSON_PTR_ERR_NONE) [[unlikely]] {
        std::string_view errView{ err.msg };
        fmt::println(stderr, "can't parse config on {}:{}", err.pos, errView);
        return {};
    }

    yyjson_val *rootArray = yyjson_doc_get_root(configDoc.get());

    yyjson_arr_iter iter = yyjson_arr_iter_with(rootArray);

    yyjson_val *configItem{};
    while ((configItem = yyjson_arr_iter_next(&iter))) [[likely]] {
        grids.emplace_back(genGridWith(configItem));
    }
    grids.shrink_to_fit();
    return ConfigHandle(new Config{ grids }, {});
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