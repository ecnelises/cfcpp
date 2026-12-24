/* cf-test
purpose = "Keep constant and type parameters distinct."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <int> constexpr int val = 1;
template <template <class> auto V> struct X {};
X<val> bad; // cf-fail
