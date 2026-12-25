/* cf-test
purpose = "Verify std::in_range, integer comparison noexcept/Mandates, and C++26 constexpr nullptr pointer hashing."
clauses = ["utility.intcmp", "unord.hash"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
#include <climits>
#include <functional>
#include <utility>
#include <version>

static_assert(__cpp_lib_integer_comparison_functions >= 202002L);

static_assert(noexcept(std::cmp_equal(-1, 0u)));
static_assert(noexcept(std::cmp_not_equal(-1, 0u)));
static_assert(noexcept(std::cmp_less(-1, 0u)));
static_assert(noexcept(std::cmp_greater(0u, -1)));
static_assert(noexcept(std::cmp_less_equal(-1, 0u)));
static_assert(noexcept(std::cmp_greater_equal(0u, -1)));
static_assert(noexcept(std::in_range<unsigned char>(42)));

static_assert(!std::cmp_equal(-1, UINT_MAX));
static_assert(std::cmp_not_equal(-1, UINT_MAX));
static_assert(std::cmp_less(-1, 0u));
static_assert(std::cmp_greater(0u, -1));
static_assert(std::cmp_less_equal(0, 0u));
static_assert(std::cmp_greater_equal(0u, 0));
static_assert(std::cmp_equal(LLONG_MAX, static_cast<unsigned long long>(LLONG_MAX)));
static_assert(std::cmp_less(LLONG_MIN, 0ull));
static_assert(std::cmp_greater(ULLONG_MAX, LLONG_MAX));

static_assert(std::in_range<unsigned char>(0));
static_assert(std::in_range<unsigned char>(255));
static_assert(!std::in_range<unsigned char>(-1));
static_assert(!std::in_range<unsigned char>(256));
static_assert(std::in_range<signed char>(-128));
static_assert(std::in_range<signed char>(127));
static_assert(!std::in_range<signed char>(128));
static_assert(!std::in_range<signed char>(-129));
static_assert(std::in_range<unsigned int>(0));
static_assert(!std::in_range<unsigned int>(-1));
static_assert(std::in_range<int>(INT_MIN));
static_assert(std::in_range<int>(INT_MAX));
static_assert(!std::in_range<int>(UINT_MAX));
static_assert(!std::in_range<int>(ULLONG_MAX));
static_assert(std::in_range<long long>(LLONG_MIN));
static_assert(!std::in_range<long long>(ULLONG_MAX));
static_assert(std::in_range<unsigned long long>(ULLONG_MAX));
static_assert(!std::in_range<unsigned long long>(-1));

#if __cplusplus >= 202603L
static_assert(std::hash<int *>{}(nullptr) == 0);
#endif

int main() {
  int neg = -1;
  unsigned int big = UINT_MAX;
  if (std::in_range<unsigned char>(neg) || !std::in_range<unsigned int>(big))
    return 1;
  if (!std::cmp_less(neg, big))
    return 2;
  return 42;
}
