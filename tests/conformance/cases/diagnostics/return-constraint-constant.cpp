/* cf-test
purpose = "The prototype parameter of a type concept cannot be a constant template parameter."
clauses = ["expr.prim.req.compound", "temp.concept", "temp.param"]
mode = "diagnose"
code = "E.constraint.concept"
*/
template<int N>
concept Just = N == 0;
static_assert(requires(int a) {
  { a } -> Just<>; // cf-fail
});
int main() { return 42; }
