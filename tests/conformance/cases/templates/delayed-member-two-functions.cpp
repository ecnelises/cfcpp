/* cf-test
purpose = "Remember uses in two independent callers."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  int f() { return X{}.n; }
};
int read(M<T> &m) { return m.f(); }
int again(M<T> &m) { return m.f(); }
struct T {
  int n = 42;
};
int main() {
  M<T> m;
  return read(m) + again(m) - 42;
}
