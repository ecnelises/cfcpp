/* cf-test
purpose = "Construction traits reject a copy with ambiguous trailing defaults, including via an array member."
clauses = ["meta.unary.prop", "class.copy.ctor", "over.match.best"]
mode = "run"
result = 42
*/
#include <type_traits>
struct X {
  X() = default;
  X(const X&, int = 1) {}
  X(const X&, double = 2) {}
};
struct Row { X x[2]; };
static_assert(!std::is_copy_constructible_v<X>);
static_assert(!std::is_copy_constructible_v<Row>);
int main() { return 42; }
