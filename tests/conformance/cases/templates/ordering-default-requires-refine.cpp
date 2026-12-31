/* cf-test
purpose = "Use a concept refinement in a class requires-clause."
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
template<class T>
  requires C<T>
struct Choice {};
template<class U>
  requires D<U>
struct Choice<U> {};
int main() { return 42; }
