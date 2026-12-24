/* cf-test
purpose = "Reject a type argument that fails a bound concept."
clauses = ["temp.arg.template", "temp.constr.concept"]
mode = "diagnose"
code = "E.template"
years = [26]
*/
template <class T>
concept Four = sizeof(T) == 4;
template <template <class> concept C, C T> struct A {};
A<Four, char> bad; // cf-fail
