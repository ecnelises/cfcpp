/* cf-test
purpose = "Reject a variable template where a concept is required."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class> constexpr bool yes = true;
template <template <class> concept C> struct X {};
X<yes> bad; // cf-fail
