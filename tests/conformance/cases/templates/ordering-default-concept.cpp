/* cf-test
purpose = "Introduce a constrained type parameter on a class specialization."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T>
concept C = sizeof(T) > 0;
template<class T> struct Choice {};
template<C T> struct Choice<T> {};
int main() { return 42; }
