/* cf-test
purpose = "A void result does not model predicate and missing arguments block invocation"
clauses = ["concept.regularinvocable","concept.predicate"]
mode = "constexpr"
*/
#include <concepts>
struct B {
  void operator()(int);
};
static_assert(std::regular_invocable<B, int> && !std::predicate<B, int> &&
              !std::invocable<B>);
