/* cf-test
purpose = "Resolve a class constant in a static member definition."
clauses = ["temp.point"]
mode = "run"
result = 42
*/
struct T;
template<class X> struct M {
  static int f() { return X{}.n; }
};
struct O {
  int get() { return M<T>::f(); }
};
struct T {
  int n = 42;
};
int main() { return O{}.get(); }
