/* cf-test
purpose = "Bind the call to a prior namespace declaration."
clauses = ["temp.dep.expr", "temp.res"]
mode = "run"
result = 42
*/
int get(int n) { return n; }
template<class T> int f(T t) {
  int n = t;
  return get(n);
}
int main() { return f(42); }
