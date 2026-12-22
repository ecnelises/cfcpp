/* cf-test
purpose = "Nonmodifiable and void operands fail the relevant move and swap constraints"
clauses = ["concepts.object","concept.swappable"]
mode = "constexpr"
*/
#include <concepts>
static_assert(!std::movable<const int> && !std::swappable<const int> &&
              !std::swappable<void> && !std::movable<void> &&
              !std::regular<void>);
