/* cf-test
purpose = "Reject equivalent constrained type parameters."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T>
concept C = sizeof(T) > 0;
template<C T> struct Choice {};
template<C U> struct Choice<U> {}; // cf-fail
int main() { return 42; }
