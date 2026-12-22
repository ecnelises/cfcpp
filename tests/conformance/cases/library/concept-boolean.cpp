/* cf-test
purpose = "A void result of negation prevents a boolean-convertible type from satisfying predicate"
clauses = ["concept.booleantestable","concept.predicate"]
mode = "constexpr"
*/
#include <concepts>
struct Bool {
  operator bool() const;
  void operator!() const;
};
struct Eq {
  Bool operator()(int, int) const;
};
static_assert(!std::predicate<Eq, int, int>);
