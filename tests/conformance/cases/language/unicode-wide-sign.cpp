/* cf-test
purpose = "Use the target wide representation in expressions and conditional preprocessing."
clauses = ["lex.ccon", "cpp.cond", "conv.prom", "basic.fundamental"]
mode = "run"
result = 42
*/
#include <type_traits>
#if defined(_WIN32)
static_assert(sizeof(wchar_t) == 2);
static_assert(std::is_unsigned_v<wchar_t>);
static_assert(std::is_same_v<decltype(+L'X'), int>);
static_assert(L'\xffff' == 65535);
#elif defined(__aarch64__) && defined(__linux__)
static_assert(sizeof(wchar_t) == 4);
static_assert(std::is_unsigned_v<wchar_t>);
static_assert(std::is_same_v<decltype(+L'X'), unsigned>);
static_assert(L'\xffffffff' == 4294967295u);
#else
static_assert(sizeof(wchar_t) == 4);
static_assert(std::is_signed_v<wchar_t>);
static_assert(std::is_same_v<decltype(+L'X'), int>);
static_assert(L'\xffffffff' == -1);
#endif
#if __SIZEOF_WCHAR_T__ == 4
#if L'\xffffffff' > 0
static_assert(wchar_t(-1) > 0);
#else
static_assert(wchar_t(-1) < 0);
#endif
#endif
int main() {
  return wchar_t(-1) > wchar_t(0) == std::is_unsigned_v<wchar_t> ? 42 : 1;
}
