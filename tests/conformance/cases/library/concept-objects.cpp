/* cf-test
purpose = "Regular integers meet object and lvalue exchange requirements but not rvalue exchange"
clauses = ["concepts.object","concept.swappable"]
mode = "constexpr"
*/
#include <concepts>
static_assert(std::regular<int> && std::movable<int> && std::swappable<int> &&
              std::swappable_with<int &, int &>);
static_assert(!std::swappable_with<int, int>);
