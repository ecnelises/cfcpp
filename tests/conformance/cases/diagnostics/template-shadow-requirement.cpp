/* cf-test
purpose = "A requires-expression parameter cannot hide a template parameter."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T>
concept HasValue = requires(int T) { T; }; // cf-fail
