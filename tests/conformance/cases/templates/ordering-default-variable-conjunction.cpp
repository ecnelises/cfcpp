/* cf-test
purpose = "Refine a variable specialization by adding another concept."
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
inline constexpr int result = 0;
template<class U>
  requires C<U> && E<U>
inline constexpr int result<U> = 42;
int main() { return 42; }
