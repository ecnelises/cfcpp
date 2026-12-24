/* cf-test
purpose = "Reject an associated constraint on a concept parameter."
clauses = ["temp.arg.template", "temp.param"]
mode = "diagnose"
code = "E.template.parameter"
years = [26]
*/
template <class T>
concept C = sizeof(T) > 1;
template <template <C T> concept P> struct X {}; // cf-fail
