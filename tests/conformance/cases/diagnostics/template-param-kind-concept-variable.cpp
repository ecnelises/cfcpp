/* cf-test
purpose = "Reject a concept where a variable template is required."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class>
concept Yes = true;
template <template <class> auto V> struct X {};
X<Yes> bad; // cf-fail
