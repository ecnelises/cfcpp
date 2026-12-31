/* cf-test
purpose = "Preserve an unused template with a dependent call."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> int f(T arg) {
  int n = 1;
  return unknown(n, arg);
}
int main() { return 42; }
