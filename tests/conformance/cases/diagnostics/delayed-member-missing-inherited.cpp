/* cf-test
purpose = "Require the base member definition when its argument remains incomplete."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class D, class A> struct Base {
  int f() { return A{}.n; } // cf-fail
};
template<class X> struct M : Base<M<X>, X> {};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
int main() { return 42; }
