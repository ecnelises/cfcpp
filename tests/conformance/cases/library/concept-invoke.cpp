/* cf-test
purpose = "Invocation concepts handle member functions as well as data members"
clauses = ["concept.invocable","concept.predicate","func.require"]
mode = "constexpr"
*/
#include <concepts>
struct X {
  bool foo(short) const;
  int x;
};
static_assert(std::invocable<decltype(&X::foo), X, int> &&
              std::predicate<decltype(&X::x), const X &>);
