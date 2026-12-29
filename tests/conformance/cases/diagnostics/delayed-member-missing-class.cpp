/* cf-test
purpose = "Diagnose an element that remains incomplete."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class T> struct M {
  int f() {
    T t; // cf-fail
    return t.n;
  }
};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
int main() { return 42; }
