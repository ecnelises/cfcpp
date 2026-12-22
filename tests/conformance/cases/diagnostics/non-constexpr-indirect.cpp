/* cf-test
purpose = "Calling an ordinary function through a constant address fails constant evaluation."
clauses = ["expr.const","expr.call"]
mode = "diagnose"
code = "E.constexpr"
*/
int runtime(int v) { return v + 1; }
constexpr auto fn = &runtime;
constexpr int result = fn(41); // cf-fail
