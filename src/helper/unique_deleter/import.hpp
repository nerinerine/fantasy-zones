// NOLINTBEGIN
#define UNIQUE_DELETER(name, deleter)                                          \
    struct name {                                                              \
        void operator()(auto val) {                                            \
            deleter(val);                                                      \
        }                                                                      \
    };
// NOLINTEND