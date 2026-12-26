#include "profile_detail.hpp"

#include <filesystem>
#include <fstream>
#include <memory>

#include <yyjson.h>
#include <spdlog/spdlog.h>

#include "../helper/unique_deleter.hpp"

constexpr size_t PRE_RESERVE_SIZE = 64;

namespace {
void configRectWith(CRect *const hit_rect, yyjson_val *config_item) {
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
        if (!yyjson_is_int(val)) {
            continue;
        }

        // 真正实现逻辑的部分
        std::string_view key_view{ yyjson_get_str(key), yyjson_get_len(key) };

        if (key_view == "left") {
            hit_rect->left = static_cast<LONG>(yyjson_get_int(val));
        } else if (key_view == "top") {
            hit_rect->top = static_cast<LONG>(yyjson_get_int(val));
        } else if (key_view == "right") {
            hit_rect->right = static_cast<LONG>(yyjson_get_int(val));
        } else if (key_view == "bottom") {
            hit_rect->bottom = static_cast<LONG>(yyjson_get_int(val));
        }
    }

    constexpr auto isValid = [](LONG min, LONG max) noexcept {
        return 0 <= min && min <= max && max <= GridItem::AXIS_DIVISIONS;
    };

    if (!isValid(hit_rect->left, hit_rect->right) ||
        !isValid(hit_rect->top, hit_rect->bottom)) [[unlikely]] {
        spdlog::warn("there is a grid out of boundary,{{"
                     "left:{},"
                     "top:{},"
                     "right:{},"
                     "bottom:{}}}",
                     hit_rect->left,
                     hit_rect->top,
                     hit_rect->right,
                     hit_rect->bottom);
    }
}

GridItem genGridWith(yyjson_val *const config_item) {
    // 一些模板代码
    yyjson_val *key{}, *val{};
    CRect rect;
    yyjson_obj_iter iter = yyjson_obj_iter_with(config_item);
    while ((key = yyjson_obj_iter_next(&iter))) [[likely]] {
        val = yyjson_obj_iter_get_val(key);
        std::string_view key_view{ yyjson_get_str(key), yyjson_get_len(key) };

        // 真正实现逻辑的部分
        if (key_view == "hitRect") {
            configRectWith(&rect, val);
        }
    }
    return GridItem{ rect };
}

using YYjsonDeleter = UniqueDeleter<yyjson_doc_free>;

} // namespace

auto loadProfile(const std::wstring_view path) -> ProfileHandle {
    GridList grids{};
    grids.reserve(PRE_RESERVE_SIZE);
    std::error_code ec{};
    auto full_path = std::filesystem::canonical(path, ec);

    if (ec) [[unlikely]] {
        spdlog::error("can't resolve config path");
        return {};
    }

    std::ifstream ifs{ full_path, std::ios::binary }; // MSVC STL 直接支持宽路径

    if (!ifs) [[unlikely]] {
        spdlog::error("can't open config file");
        return {};
    }

    const std::string json_text{ std::istreambuf_iterator<char>{ ifs },
                                 std::istreambuf_iterator<char>{} };

    auto config_doc = std::unique_ptr<yyjson_doc, YYjsonDeleter>(
        yyjson_read(json_text.data(), json_text.size(), YYJSON_READ_NOFLAG),
        {});

    if (!config_doc) [[unlikely]] {
        spdlog::error("can't parse config");
        return {};
    }

    yyjson_val *root_array = yyjson_doc_get_root(config_doc.get());

    if (!yyjson_is_arr(root_array)) [[unlikely]] {
        spdlog::error("config root must be an array");
        return {};
    }

    yyjson_arr_iter iter = yyjson_arr_iter_with(root_array);

    yyjson_val *config_item{};
    while ((config_item = yyjson_arr_iter_next(&iter))) [[likely]] {
        grids.emplace_back(genGridWith(config_item));
    }
    grids.shrink_to_fit();
    return ProfileHandle(new Profile{ std::move(grids) }, {});
}

auto unwrapProfile(const Profile &conf) -> const GridList & {
    return conf.val;
}
auto unwrapProfile(Profile &conf) -> GridList & {
    return conf.val;
}

// 有点不优雅...
// 但是就好像史掉在了地上
// 只要用餐巾纸裹住就可以捡起来一样
// 这点小小的妥协只要被包裹在封装中
// 就没有问题吧...大概
void ProfileDeleter::operator()(Profile *cfg) noexcept {
    // NOLINTNEXTLINE
    delete cfg;
}
