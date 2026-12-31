/* cf-test
purpose = "Refine the primary constrained type parameter through a named concept."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T>
concept C = sizeof(T) > 0;
template<class T>
concept D = C<T> && sizeof(T) > 1;
template<C T> struct Choice {};
template<D U> struct Choice<U> {};
int main() { return 42; }
