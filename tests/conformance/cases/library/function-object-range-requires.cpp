/* cf-test
purpose = "A less-than operator alone satisfies transparent less but fails the range total order requirement"
clauses = ["range.cmp","comparisons"]
mode = "constexpr"
*/
#include <functional>
struct OneWay {
  constexpr bool operator<(OneWay) const { return false; }
};
static_assert(std::is_invocable_v<std::less<>, OneWay, OneWay>);
static_assert(!std::is_invocable_v<std::ranges::less, OneWay, OneWay>);
static_assert(!std::is_invocable_v<std::plus<>, OneWay, OneWay>);
