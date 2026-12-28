/* cf-test
purpose = "An empty list after a variable template name cannot turn it into a type concept."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "diagnose"
code = "E.constraint.concept"
*/
template<class T> constexpr bool Just = true;
static_assert(requires(int a) {
  { a } -> Just<>; // cf-fail
});
int main() { return 42; }
