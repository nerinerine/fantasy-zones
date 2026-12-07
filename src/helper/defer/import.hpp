// NOLINTBEGIN
#define COMBINE_INNER_(A, B) A##B
#define COMBINE_INNER(A, B) COMBINE_INNER_(A, B)
#define COMBIME(name) COMBINE_INNER(name##_, __LINE__)

#if __has_include(<gsl/util>)
#define DEFER(...) auto COMBIME(defer) = gsl::finally(__VA_ARGS__)
#elif __has_include(<wil/scope_exit.h>)
#define DEFER(...) auto COMBIME(defer) = wil::scope_exit(__VA_ARGS__)
#endif
// NOLINTEND