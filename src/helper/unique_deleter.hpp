#pragma once
// d指导倾情提供。居然这样都能推出正确的val类型吗，编译器还是太权威了
template <auto Deleter> struct UniqueDeleter {
    void operator()(auto val) const noexcept {
        Deleter(val);
    }
};