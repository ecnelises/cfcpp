/* cf-test
purpose = "Require both pair elements to have complete types."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class A, class B> struct Pair {
  A a; // cf-fail
  B b;
};
template<class X> struct M {
  int f() {
    Pair<X, int> p{};
    return p.a.n;
  }
};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
int main() { return 42; }
