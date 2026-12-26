/* cf-test
purpose = "A constant template parameter cannot repeat a type parameter name."
clauses = ["temp.local"]
mode = "diagnose"
code = "E.template.shadow"
*/
template<class T, int T> struct Box {}; // cf-fail
