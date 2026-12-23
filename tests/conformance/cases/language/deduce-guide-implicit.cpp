/* cf-test
purpose = "A more specialized implicit guide takes priority over a generic user-written guide."
clauses = ["over.match.class.deduct","over.match.best"]
mode = "run"
result = 42
*/
template <class T> struct V {
  T n;
  V(T *v) : n(*v) {}
};
template <class T> V(T) -> V<char>;
int main() {
  int a = 38;
  V v{&a};
  return v.n + sizeof(v.n);
}
