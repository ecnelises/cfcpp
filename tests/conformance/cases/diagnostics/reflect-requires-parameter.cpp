/* cf-test
purpose = "Reflection of a local requirement parameter is ill-formed"
clauses = ["expr.reflect", "expr.prim.req"]
mode = "diagnose"
code = "E.reflect.parameter"
years = [26]
*/
constexpr bool test = requires(int x) {
  ^^x; // cf-fail
};
