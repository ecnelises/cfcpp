/* cf-test
purpose = "Reject a class template where a variable template is required."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class> struct Box {};
template <template <class> auto V> struct X {};
X<Box> bad; // cf-fail
