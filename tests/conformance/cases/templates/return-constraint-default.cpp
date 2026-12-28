/* cf-test
purpose = "Supply the default type following the implicit result type."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "run"
result = 42
*/
template<class T, class U = int>
concept Just = sizeof(U) == sizeof(T);
static_assert(requires(int a) {
  { a } -> Just<>;
});
int main() { return 42; }
