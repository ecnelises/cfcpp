/* cf-test
purpose = "A default argument is evaluated separately for each call"
clauses = ["temp.inst","dcl.fct.default"]
mode = "run"
result = 42
hosted = false
*/
int n = 19;
template <class T> int f(T, int v = ++n) { return v; }
int main() {
  int a = f(0);
  int b = f(0);
  return a + b + 1;
}
