/* cf-test
purpose = "Resolve an earlier request even if a later use sees the complete type."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  int f() { return X{}.n; }
};
int read(M<T> &m) { return m.f(); }
struct T {
  int n = 42;
};
int later(M<T> &m) { return m.f(); }
int main() {
  M<T> m;
  return read(m) + later(m) - 42;
}
