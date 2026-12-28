/* cf-test
purpose = "A concept with a type parameter pack receives the implicit argument as its only element."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class... T>
concept C = sizeof...(T) == 1;
static_assert(requires(int x) {
  { x } -> C<>;
});
int main() { return 42; }
