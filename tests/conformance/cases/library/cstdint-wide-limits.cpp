/* cf-test
purpose = "Match promoted wide limits and plain character signedness to the target."
clauses = ["cstdint.syn", "climits.syn", "cwctype.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <climits>
#include <cstdint>
#include <cwctype>
#include <limits>
static_assert(std::numeric_limits<wchar_t>::max() == WCHAR_MAX);
static_assert(std::numeric_limits<wchar_t>::min() == WCHAR_MIN);
static_assert(std::numeric_limits<std::wint_t>::max() == WINT_MAX);
static_assert(std::numeric_limits<std::wint_t>::min() == WINT_MIN);
static_assert(CHAR_MIN == std::numeric_limits<char>::min());
static_assert(CHAR_MAX == std::numeric_limits<char>::max());
static_assert(std::is_same_v<decltype(WCHAR_MAX), decltype(+wchar_t())>);
static_assert(std::is_same_v<decltype(WINT_MIN), decltype(+std::wint_t())>);
static_assert(SIG_ATOMIC_MIN == INT_MIN && SIG_ATOMIC_MAX == INT_MAX);
int main() { return 42; }
