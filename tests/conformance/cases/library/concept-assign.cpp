/* cf-test
purpose = "An assignment operation alone is insufficient when no common reference exists"
clauses = ["concept.assignable","concept.commonref"]
mode = "constexpr"
*/
#include <concepts>
struct A {
  A &operator=(int);
};
static_assert(std::is_assignable_v<A &, int> &&
              !std::assignable_from<A &, int>);
