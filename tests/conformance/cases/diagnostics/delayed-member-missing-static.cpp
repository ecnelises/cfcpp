/* cf-test
purpose = "Instantiate a required static member."
clauses = ["temp.point"]
mode = "diagnose"
code = "E.sema"
*/
struct T;
template<class X> struct M {
  static int f() { return X{}.n; } // cf-fail
};
struct O {
  int get() { return M<T>::f(); }
};
int main() { return 42; }
