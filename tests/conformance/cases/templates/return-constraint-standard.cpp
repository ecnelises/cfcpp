/* cf-test
purpose = "Resolve a qualified standard concept and apply the explicit argument after the result type."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
#include <concepts>
static_assert(requires(int x) {
  { x } -> std::same_as<int &>;
  { x + 1 } -> std::convertible_to<int>;
});
int main() { return 42; }
