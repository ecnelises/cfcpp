/* cf-test
purpose = "A potentially throwing mutable member assignment affects an implicit assignment specification."
clauses = ["class.copy.assign", "except.spec"]
mode = "constexpr"
*/
#include <type_traits>
struct Value {
  int n = 0;
  constexpr Value& operator=(Value&) { n = 17; return *this; }
  constexpr Value& operator=(const Value&) noexcept { n = 25; return *this; }
};
struct Basic { Value v; };
struct WithMutable { mutable Value v; };
static_assert(std::is_nothrow_assignable_v<Basic&, Basic&>);
static_assert(!std::is_nothrow_assignable_v<WithMutable&, const WithMutable&>);
