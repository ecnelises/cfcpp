/* cf-test
purpose = "Check the kind of a default template argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class>
concept Yes = true;
template <template <class> auto V = Yes> struct X {};
X<> bad; // cf-fail
