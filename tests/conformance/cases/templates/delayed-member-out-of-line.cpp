/* cf-test
purpose = "Retain the environment of a separately defined member."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  int f();
};
template<class A> int M<A>::f() { return A{}.n; }
struct O {
  M<T> m;
  int get() { return m.f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
