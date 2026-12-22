/* cf-test
purpose = "Integral limits respect signedness, cv qualification, bool and the target data model."
clauses = ["numeric.limits.members"]
mode = "constexpr"
*/
#include <limits>
#include <climits>
static_assert(std::numeric_limits<bool>::digits == 1);
static_assert(std::numeric_limits<const long>::max() == LONG_MAX);
static_assert(std::numeric_limits<long long>::lowest() == LLONG_MIN);
static_assert(std::numeric_limits<unsigned long long>::max() == ULLONG_MAX);
static_assert(std::numeric_limits<unsigned char>::is_modulo);
static_assert(!std::numeric_limits<int>::is_modulo);
static_assert(std::numeric_limits<char>::min() == CHAR_MIN);
static_assert(std::numeric_limits<char>::max() == CHAR_MAX);
