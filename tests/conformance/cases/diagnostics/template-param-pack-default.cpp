/* cf-test
purpose = "Reject a default on a variable template parameter pack."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template.parameter"
years = [26]
*/
template <class> constexpr int n = 42;
template <template <class> auto... V = n> struct X {}; // cf-fail
