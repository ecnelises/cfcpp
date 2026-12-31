/* cf-test
purpose = "Leave lookup with a type-dependent array for instantiation."
clauses = ["temp.dep.expr"]
mode = "run"
result = 42
*/
template<class T> int run(T t, int n) {
  int v[sizeof(T)]{};
  return missing(v);
  return 0;
}
int main() { return 42; }
