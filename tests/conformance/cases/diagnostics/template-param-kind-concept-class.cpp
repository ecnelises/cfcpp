/* cf-test
purpose = "Reject a concept as a type template argument."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [20, 23, 26]
*/
template <class>
concept Yes = true;
template <template <class> class C> struct X {};
X<Yes> bad; // cf-fail
