/* cf-test
purpose = "Constrain a mixed list through a value predicate."
clauses = ["temp.spec.partial.general", "temp.constr.order"]
mode = "run"
result = 42
[cxx20]
clauses = ["temp.class.spec", "temp.constr.order"]
*/
template<class T, int N> inline constexpr int result = 0;
template<class U, int M>
  requires(M > 0)
inline constexpr int result<U, M> = 42;
int main() { return 42; }
