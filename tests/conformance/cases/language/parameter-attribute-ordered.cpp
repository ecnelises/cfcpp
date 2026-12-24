/* cf-test
purpose = "Prefer an attributed pointer overload after partial ordering."
clauses = ["temp.deduct.call", "temp.func.order"]
mode = "run"
result = 42
*/
template <class T> int f(T x) { return 1; }
template <class T> int f(T *x [[maybe_unused]]) { return *x; }
int main() {
  int x = 42;
  return f(&x);
}
