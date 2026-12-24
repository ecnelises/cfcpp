/* cf-test
purpose = "Reject a non-template variable."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
constexpr int n = 42;
template <template <class> auto V> struct X {};
X<n> bad; // cf-fail
