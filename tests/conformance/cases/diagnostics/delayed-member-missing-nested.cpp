/* cf-test
purpose = "Check the element type even inside a nested member class."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class U> struct M {
  struct I {
    int f() { return U{}.n; } // cf-fail
  };
};
struct O {
  M<T>::I m;
  int get() { return m.f(); }
};
int main() { return 42; }
