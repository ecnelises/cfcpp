/* cf-test
purpose = "Check the kind of every element in a template parameter pack."
clauses = ["temp.arg.template", "temp.variadic"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class>
concept Yes = true;
template <class> constexpr bool val = true;
template <template <class> concept... P> struct X {};
X<Yes, val> bad; // cf-fail
