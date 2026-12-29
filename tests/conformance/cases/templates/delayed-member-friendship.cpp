/* cf-test
purpose = "Preserve member access granted to the specialization."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  int f() { return X{}.n; }
};
int read(M<T> &m) { return m.f(); }
class T {
  int n = 42;
  friend struct M<T>;
};
int main() {
  M<T> m;
  return read(m);
}
