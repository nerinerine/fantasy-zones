#pragma once

#include <memory>
#include <type_traits>

#include <Windows.h>

#include "../helper/unique_deleter.hpp"

using UniqueHHOOK = std::unique_ptr<std::remove_pointer_t<HHOOK>,
                                    UniqueDeleter<::UnhookWindowsHookEx>>;
using UniqueHWINEVENTHOOK =
    std::unique_ptr<std::remove_pointer_t<HWINEVENTHOOK>,
                    UniqueDeleter<::UnhookWinEvent>>;
