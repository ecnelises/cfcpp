/* cf-test
purpose = "Reject a function template as a variable template argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class> int f();
template <template <class> auto V> struct X {};
X<f> bad; // cf-fail
