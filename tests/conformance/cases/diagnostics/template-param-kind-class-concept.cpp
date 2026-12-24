/* cf-test
purpose = "Reject a class template where a concept is required."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class> struct Box {};
template <template <class> concept P> struct X {};
X<Box> bad; // cf-fail
