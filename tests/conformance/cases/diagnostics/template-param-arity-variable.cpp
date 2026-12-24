/* cf-test
purpose = "Reject a variable template with too many required arguments."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class, class> constexpr int val = 1;
template <template <class> auto V> struct X {};
X<val> bad; // cf-fail
