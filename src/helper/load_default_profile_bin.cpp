#include "load_default_profile_bin.hpp"

#include "../res/resource.h"
#include <windows.h>

std::string_view loadDefaultProfileBin() {
    auto resource_handle = ::FindResource(nullptr,
                                          MAKEINTRESOURCEW(IDR_PROFILE),
                                          RT_RCDATA);

    if (!resource_handle) {
        return {};
    }

    auto data_handle = LoadResource(nullptr, resource_handle);
    auto data_pointer = static_cast<const char *>(LockResource(data_handle));

    auto size = SizeofResource(nullptr, resource_handle);

    if (!data_pointer || size <= 0) {
        return {};
    }

    return { data_pointer, size };
}