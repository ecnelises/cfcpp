/* cf-test
purpose = "Check sizeof on a type never completed."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.template"
*/
struct T;
template<class X> struct M {
  int f() { return sizeof(X) == sizeof(int) ? 42 : 1; } // cf-fail
};
struct O {
  M<T> m;
  int get() { return m.f(); }
};
int main() { return 42; }
