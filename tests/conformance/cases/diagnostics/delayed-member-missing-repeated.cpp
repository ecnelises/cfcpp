/* cf-test
purpose = "Retain repeated requests if the type is never completed."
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
  int get() { return m.f() + m.f() - 42; }
};
int main() { return 42; }
