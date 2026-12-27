/* cf-test
purpose = "A default argument can throw even when a selected constructor cannot."
clauses = ["meta.unary.prop", "meta.rel", "dcl.fct.default", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
#include <type_traits>
int calls;
int next() { ++calls; return 21; }
struct Value {
  int n;
  Value(int a, int b = next()) noexcept : n(a + b) {}
};
struct Empty { Empty(int = next()) noexcept {} };
static_assert(std::is_constructible_v<Value, int>);
static_assert(!std::is_nothrow_constructible_v<Value, int>);
static_assert(std::is_nothrow_constructible_v<Value, int, int>);
static_assert(!std::is_nothrow_convertible_v<int, Value>);
static_assert(!std::is_nothrow_constructible_v<const Value &, int>);
static_assert(!std::is_nothrow_convertible_v<int, Value &&>);
static_assert(!std::is_nothrow_default_constructible_v<Empty>);
static_assert(std::is_nothrow_constructible_v<Empty, int>);
int main() {
  if (calls) return 1;
  Value v = 21;
  return calls == 1 ? v.n : 2;
}
