/* cf-test
purpose = "Add a requires-clause to an otherwise identical variable specialization."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T>
concept C = sizeof(T) > 0;
template<class T> inline constexpr int result = 0;
template<class U>
  requires C<U>
inline constexpr int result<U> = 42;
int main() { return 42; }
