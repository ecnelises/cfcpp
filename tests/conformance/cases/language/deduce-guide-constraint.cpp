/* cf-test
purpose = "Constraint ordering breaks the tie between guides with equivalent parameter patterns."
clauses = ["over.match.class.deduct","temp.constr.order"]
mode = "run"
result = 42
*/
template <class T> struct V {
  T n;
};
template <class T> V(T) -> V<int>;
template <class T>
  requires(sizeof(T) > 1)
V(T) -> V<long long>;
int main() {
  V v{34};
  return v.n + sizeof(v.n);
}
