/* cf-test
purpose = "Instantiate a member using an alias of the element type."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  using U = X;
  int f() { return U{}.n; }
};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
