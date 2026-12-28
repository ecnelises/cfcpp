/* cf-test
purpose = "Reject a variable template even if its value would be true."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "diagnose"
code = "E.constraint.concept"
*/
template<class T> constexpr bool Just = true;
static_assert(requires(int a) {
  { a } -> Just; // cf-fail
});
int main() { return 42; }
