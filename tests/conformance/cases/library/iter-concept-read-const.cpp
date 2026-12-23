/* cf-test
purpose = "Require identical reference types through a const and mutable iterator"
clauses = ["iterator.concept.readable"]
mode = "constexpr"
*/
#include <iterator>
struct I {
  using value_type = int;
  int operator*() const { return 42; }
  int &operator*();
};
static_assert(!std::indirectly_readable<I>);
