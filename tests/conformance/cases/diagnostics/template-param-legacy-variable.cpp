/* cf-test
purpose = "Reject a variable template parameter before C++26."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.version"
years = [20, 23]
*/
template <template <class> auto V> struct X {}; // cf-fail
