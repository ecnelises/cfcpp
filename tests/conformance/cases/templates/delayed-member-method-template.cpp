/* cf-test
purpose = "Bind the method template argument separately from the class argument."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class A> struct M {
  template<class U> int f(U u) { return A{}.n + u; }
};
struct O {
  M<T> m;
  int get() { return m.f(0); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
