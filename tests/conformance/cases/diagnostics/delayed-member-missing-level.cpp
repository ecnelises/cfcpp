/* cf-test
purpose = "Check nested requests during final instantiation."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class X> struct M {
  int g() { return X{}.n; } // cf-fail
  int f() { return g(); }
};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
int main() { return 42; }
