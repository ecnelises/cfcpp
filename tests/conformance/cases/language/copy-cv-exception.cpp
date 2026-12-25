/* cf-test
purpose = "The selected const overload determines the implicit copy exception specification."
clauses = ["class.copy.ctor", "except.spec"]
mode = "constexpr"
*/
#include <type_traits>
struct Value {
  int n;
  constexpr Value() : n(0) {}
  constexpr Value(Value&) : n(17) {}
  constexpr Value(const Value&) noexcept : n(25) {}
};
struct Basic { Value v; };
struct WithMutable { mutable Value v; };
static_assert(std::is_nothrow_constructible_v<Basic, Basic&>);
static_assert(!std::is_nothrow_constructible_v<WithMutable, const WithMutable&>);
