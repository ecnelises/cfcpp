/* cf-test
purpose = "Reject a distinct concept with no shared atomic constraint."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "diagnose"
code = "E.template.specialization"
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T>
concept C = sizeof(T) > 0;
template<class T>
concept E = sizeof(T) > 1;
template<C T> struct Choice {};
template<E U> struct Choice<U> {}; // cf-fail
int main() { return 42; }
