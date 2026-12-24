/* cf-test
purpose = "Reject an ordinary type where a concept is required."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <template <class> concept C> struct X {};
X<int> bad; // cf-fail
