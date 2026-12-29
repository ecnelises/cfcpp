/* cf-test
purpose = "Require the element type deduced by the partial specialization."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class A> struct M;
template<class X> struct M<X *> {
  int f() { return X{}.n; } // cf-fail
};
struct O {
  M<T *> m;
  int get() { return m.f(); }
};
int main() { return 42; }
