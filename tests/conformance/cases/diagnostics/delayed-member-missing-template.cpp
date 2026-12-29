/* cf-test
purpose = "Keep the use of a member function template."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class A> struct M {
  template<class U> int f(U u) { return A{}.n + u; } // cf-fail
};
struct O {
  M<T> m;
  int get() { return m.f(0); }
};
int main() { return 42; }
