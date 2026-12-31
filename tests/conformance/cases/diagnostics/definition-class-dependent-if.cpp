/* cf-test
purpose = "Check a non-dependent call within a dependent selection."
clauses = ["temp.dep.expr", "stmt.if"]
mode = "diagnose"
code = "E.lookup.name"
*/
template<class T> struct A {
  int f(T t, int p = 0) {
    if constexpr (sizeof(T) == 1)
      return unknown(42); // cf-fail
    return 42;
  }
};
int main() { return 42; }
