/* cf-test
purpose = "Keep distinct pointer and non-pointer overloads and select the more specialized one."
clauses = ["temp.fct", "temp.func.order"]
mode = "run"
result = 42
*/
template<class T> int(f)(T x) { return 0; }
template<class U> int f(U *x) { return *x; }
int main() {
  int n = 42;
  return f(&n);
}
