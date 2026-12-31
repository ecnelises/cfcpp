/* cf-test
purpose = "Diagnose independent requirements on a variable specialization."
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
template<C T> inline constexpr int result = 0;
template<E U> inline constexpr int result<U> = 42; // cf-fail
int main() { return 42; }
