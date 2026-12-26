/* cf-test
purpose = "A variable template cannot bind the name of its template parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T>
constexpr int T = 42; // cf-fail
