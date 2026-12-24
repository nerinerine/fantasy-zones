#pragma once
#include <memory>
#include <array>
#include <concepts>
#include <utility>
#include <exception>

#include <ffi.h>
#include <spdlog/spdlog.h>

#include "../helper/unique_deleter.hpp"

// 使用libffi创建closure的方式解决了callback不能附加user_data的问题
// 除了入参类型转换的部分可能存在问题，其他的部分都用比较优雅的方式解决了
// 虽然知道微软不给llhook的callback附加user_data是有性能或者其他各种各样的考虑
// （可能也有点历史问题在里面）
// 但这并不妨碍我们软8分钱不是吗（

using uniqueClosure =
    std::unique_ptr<ffi_closure, UniqueDeleter<ffi_closure_free>>;

using FfiCallBack = void (*)(ffi_cif *cif,
                             void *ret,
                             void **args,
                             void *user_data);

template <typename T, size_t ARG_SIZE>
concept isFfiClosureHook = requires {
    { T::getArgTypes() } -> std::same_as<std::array<ffi_type *, ARG_SIZE> &>;
    { T::getReturnType() } -> std::same_as<ffi_type *>;
    { T::getCallBack() } -> std::same_as<FfiCallBack>;
};

template <typename TDerived, typename TUserData, size_t V_ARG_SIZE>
class FfiClosureBase {
    // 用户**应当**自行保证在构造/析构函数中管理hook对象
  public:
    static constexpr size_t ARG_SIZE = V_ARG_SIZE;
    FfiClosureBase(std::shared_ptr<TUserData> user_data)
        : m_closure(nullptr, {}),
          m_cif(std::make_unique<ffi_cif>()),
          m_user_data(std::move(user_data)) {
        static_assert(isFfiClosureHook<TDerived, ARG_SIZE>);

        auto &types = TDerived::getArgTypes();
        auto stat = ffi_prep_cif(m_cif.get(),
                                 FFI_DEFAULT_ABI,
                                 types.size(),
                                 TDerived::getReturnType(),
                                 types.data());

        if (stat != FFI_OK) [[unlikely]] {
            spdlog::error("can't init ffi_cif:{}", static_cast<int>(stat));
            std::terminate();
        }

        m_closure.reset(static_cast<ffi_closure *>(
            ffi_closure_alloc(sizeof(ffi_closure), &m_code)));
        if (!m_closure) [[unlikely]] {
            spdlog::error("can't alloc closure");
            std::terminate();
        }

        stat = ffi_prep_closure_loc(m_closure.get(),
                                    m_cif.get(),
                                    TDerived::getCallBack(),
                                    m_user_data.get(),
                                    m_code);
        if (stat != FFI_OK) [[unlikely]] {
            spdlog::error("can't config closure:{}", static_cast<int>(stat));
            std::terminate();
        }
    }

    FfiClosureBase(FfiClosureBase &&rhs) noexcept
        : m_code(rhs.m_code),
          m_closure(std::move(rhs.m_closure)),
          m_cif(std::move(rhs.m_cif)),
          m_user_data(std::move(rhs.m_user_data)) {
        rhs.m_code = nullptr;
    }

    FfiClosureBase &operator=(FfiClosureBase &&rhs) noexcept {
        if (this == &rhs) {
            return *this;
        }

        m_code = rhs.m_code;
        m_closure = std::move(rhs.m_closure);
        m_cif = std::move(rhs.m_cif);
        m_user_data = std::move(rhs.m_user_data);

        rhs.m_code = nullptr;
        return *this;
    }

    FfiClosureBase(const FfiClosureBase &) = delete;
    FfiClosureBase &operator=(const FfiClosureBase &) = delete;

    static TUserData &parseUserData(void *ptr) {
        return *static_cast<TUserData *>(ptr);
    }

  protected:
    [[nodiscard]] void *getCode() {
        return m_code;
    }

    ~FfiClosureBase() = default;

  private:
    void *m_code{};
    uniqueClosure m_closure;
    std::unique_ptr<ffi_cif> m_cif;
    std::shared_ptr<TUserData> m_user_data;
};