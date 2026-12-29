/* cf-test
purpose = "Evaluate an element size in a runtime specialization."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  int f() { return sizeof(X) == sizeof(int) ? 42 : 1; }
};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
