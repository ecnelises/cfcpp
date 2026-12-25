/* cf-test
purpose = "The non-throwing copy determines construction from an rvalue after a defaulted move is ignored."
clauses = ["class.copy.ctor", "except.spec"]
mode = "constexpr"
*/
#include <type_traits>
struct Value {
  int n = 1;
  Value() = default;
  Value(const Value&) noexcept : n(42) {}
  Value(Value&&) = delete;
};
struct Holder {
  Value value;
  Holder() = default;
  Holder(const Holder&) = default;
  Holder(Holder&&) = default;
};
static_assert(std::is_nothrow_move_constructible_v<Holder>);
