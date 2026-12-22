/* cf-test
purpose = "The optional feature macros expose monadic operations and the later range and reference support only in their respective editions."
clauses = ["version.syn","optional.syn"]
mode = "constexpr"
*/
#include <version>
#if __cplusplus >= 202603L
static_assert(__cpp_lib_optional >= 202506L);
static_assert(__cpp_lib_optional_range_support >= 202406L);
#elif __cplusplus >= 202302L
static_assert(__cpp_lib_optional >= 202110L);
#else
static_assert(__cpp_lib_optional >= 201606L);
#endif
#if __cplusplus < 202603L && defined(__cpp_lib_optional_range_support)
#error optional range support predates this mode
#endif
#include <optional>
static_assert(std::optional<int>(42).value() == 42);
