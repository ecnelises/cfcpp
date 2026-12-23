/* cf-test
purpose = "A primary variable template cannot declare a nonfinal constant pack"
clauses = ["temp.param","temp.variadic"]
mode = "diagnose"
code = "E.template.pack"
*/
template <int... A, int N> constexpr int v = N; // cf-fail
