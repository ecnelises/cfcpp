/* cf-test
purpose = "Compare nested parameter kinds when matching template arguments."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <template <class> concept C> struct A {};
template <template <template <class> auto> class T> struct X {};
X<A> bad; // cf-fail
