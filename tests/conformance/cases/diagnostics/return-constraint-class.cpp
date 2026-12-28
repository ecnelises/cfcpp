/* cf-test
purpose = "A class template cannot constrain a compound requirement."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "diagnose"
code = "E.constraint.concept"
*/
template<class T> struct Just {};
static_assert(requires(int a) {
  { a } -> Just<>; // cf-fail
});
int main() { return 42; }
