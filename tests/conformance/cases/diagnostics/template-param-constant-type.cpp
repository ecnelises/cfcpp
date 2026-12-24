/* cf-test
purpose = "Compare types of unnamed constant parameters."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <long> constexpr int val = 1;
template <template <int> auto V> struct X {};
X<val> bad; // cf-fail
