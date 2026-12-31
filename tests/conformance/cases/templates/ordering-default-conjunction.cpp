/* cf-test
purpose = "Introduce a new conjunct alongside the original concept."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T>
concept C = sizeof(T) > 0;
template<class T>
concept E = sizeof(T) > 1;
template<class T>
  requires C<T>
struct Choice {};
template<class U>
  requires C<U> && E<U>
struct Choice<U> {};
int main() { return 42; }
