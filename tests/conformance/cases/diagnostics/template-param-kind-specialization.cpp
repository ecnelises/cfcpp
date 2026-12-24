/* cf-test
purpose = "Require a template name instead of a variable specialization."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class> constexpr int v = 42;
template <template <class> auto V> struct X {};
X<v<int>> bad; // cf-fail
