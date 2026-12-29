/* cf-test
purpose = "Resolve a member of a dependent base."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class D, class A> struct Base {
  int f() { return A{}.n; }
};
template<class X> struct M : Base<M<X>, X> {};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
