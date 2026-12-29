/* cf-test
purpose = "Resolve a second member requested by a pending definition."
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
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
