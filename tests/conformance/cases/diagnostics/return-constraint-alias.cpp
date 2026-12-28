/* cf-test
purpose = "An alias template is not a concept-name."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "diagnose"
code = "E.constraint.concept"
*/
template<class> using C = int;
static_assert(requires(int a) {
  { a } -> C; // cf-fail
});
int main() { return 42; }
