/* cf-test
purpose = "Share the request from an ordinary constructor and a method."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  int g() { return X{}.n; }
  int f() { return g(); }
};
struct O {
  M<T> m;
  O() { m.f(); }
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
