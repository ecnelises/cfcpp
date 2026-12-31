/* cf-test
purpose = "Keep a non-type template parameter callable until substitution."
clauses = ["basic.scope.temp"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<auto get> int f() { return get(42); }
};
int main() { return 42; }
