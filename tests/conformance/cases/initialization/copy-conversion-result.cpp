/* cf-test
purpose = "The result of a selected conversion function directly initializes a class destination, including explicit copy and move constructors."
clauses = ["dcl.init", "over.match.copy", "class.conv.fct", "class.copy.ctor", "meta.rel"]
mode = "run"
result = 42
*/
#include <type_traits>
struct Value {
  int n = 12;
  Value() = default;
  explicit Value(const Value &v) noexcept : n(v.n + 1) {}
  explicit Value(Value &&v) noexcept : n(v.n + 4) {}
};
struct Ref {
  Value v;
  operator Value &() noexcept { return v; }
};
struct Move {
  Value v;
  operator Value &&() noexcept { return static_cast<Value &&>(v); }
};
static_assert(std::is_nothrow_convertible_v<Ref &, Value>);
static_assert(std::is_convertible_v<Move, Value>);
static_assert(!std::is_convertible_v<Value &, Value>);
int take(Value v) { return v.n; }
int main() {
  Ref ref;
  Value x = ref;
  return x.n + take(ref) + take(Move{});
}
