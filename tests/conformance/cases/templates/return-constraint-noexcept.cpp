/* cf-test
purpose = "Check noexcept and an empty return type constraint together."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class T, class... Us>
concept Just = sizeof...(Us) == 0 && sizeof(T) == 4;
static_assert(requires(int a) {
  { a } noexcept -> Just<>;
});
int main() { return 42; }
