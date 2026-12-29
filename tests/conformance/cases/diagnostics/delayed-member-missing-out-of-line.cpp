/* cf-test
purpose = "Preserve a request for a separately defined member."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class X> struct M {
  int f();
};
template<class A> int M<A>::f() { return A{}.n; } // cf-fail
struct O {
  M<T> m;
  int get() { return m.f(); }
};
int main() { return 42; }
