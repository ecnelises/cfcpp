/* cf-test
purpose = "Reject a variable template as a type template argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [20, 23, 26]
*/
template <class> constexpr int n = 42;
template <template <class> class C> struct X {};
X<n> bad; // cf-fail
