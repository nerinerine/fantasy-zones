#pragma once
#include <memory>
#include <array>
#include <concepts>

#include <ffi.h>
#include <spdlog/spdlog.h>

template <typename T, size_t ARG_SIZE>
concept isFfiClosureHook = requires(T v) {
    { T::getArgTypes() } -> std::same_as<std::array<ffi_type *, ARG_SIZE> &>;
    { T::getReturnType() } -> std::same_as<ffi_type *>;
    {
        v->getCallBack()
    } -> std::same_as<
        void (*)(ffi_cif * cif, void *ret, void * * args, void *user_data)>;
};

template <typename TDerived, typename TUserData, size_t ARG_SIZE>
class FfiClosureBase {
    // 用户**应当**自行保证在构造/析构函数中管理hook对象
  public:
    FfiClosureBase(std::shared_ptr<TUserData> user_data)
        : m_cif(std::make_unique<ffi_cif>()), m_user_data(user_data) {
        static_assert(isFfiClosureHook<TDerived, ARG_SIZE>);

        auto *self = static_cast<TDerived *>(this);
        const auto &types = TDerived::getArgTypes();
        auto stat = ffi_prep_cif(m_cif.get(),
                                 FFI_DEFAULT_ABI,
                                 types.size(),
                                 TDerived::getReturnType(),
                                 types.data());

        if (stat != FFI_OK) [[unlikely]] {
            spdlog::error("can't init ffi_cif:{}", static_cast<int>(stat));
            std::terminate();
        }

        m_closure = static_cast<ffi_closure *>(
            ffi_closure_alloc(sizeof(ffi_closure), &m_code));
        if (!m_closure) [[unlikely]] {
            spdlog::error("can't alloc closure");
            std::terminate();
        }

        stat = ffi_prep_closure_loc(m_closure,
                                    m_cif.get(),
                                    self->getCallBack(),
                                    m_user_data.get(),
                                    m_code);
        if (stat != FFI_OK) [[unlikely]] {
            spdlog::error("can't config closure:{}", static_cast<int>(stat));
            std::terminate();
        }
    }

    FfiClosureBase(FfiClosureBase &&rhs)
        : m_cif(std::move(rhs.m_cif)),
          m_closure(rhs.m_closure),
          m_user_data(std::move(rhs.m_user_data)) {
        rhs.m_closure = nullptr;
    }

    FfiClosureBase &operator=(FfiClosureBase &&rhs) {
        if (this == &rhs) {
            return *this;
        }

        cleanUp();

        m_cif = std::move(rhs.m_cif);
        m_closure = rhs.m_closure;
        m_user_data = std::move(rhs.m_user_data);

        rhs.m_closure = nullptr;
        return *this;
    }

    FfiClosureBase(const FfiClosureBase &) = delete;
    FfiClosureBase &operator=(const FfiClosureBase &) = delete;

  protected:
    [[nodiscard]] void *getCode() {
        return m_code;
    }

    ~FfiClosureBase() {
        cleanUp();
    }

  private:
    void cleanUp() {
        auto *self = static_cast<TDerived *>(this);
        if (m_closure) {
            ffi_closure_free(m_closure);
        }
        m_closure = nullptr;
        m_cif = nullptr;
    }
    void *m_code{};
    ffi_closure *m_closure{};
    std::unique_ptr<ffi_cif> m_cif;
    std::shared_ptr<TUserData> m_user_data;
};