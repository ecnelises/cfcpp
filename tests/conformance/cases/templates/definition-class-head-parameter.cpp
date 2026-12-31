/* cf-test
purpose = "Keep a dependent function parameter callable until substitution."
clauses = ["basic.scope.temp"]
mode = "run"
result = 42
*/
template<class T> struct A {
  template<class X> int f(X get) { return get(42); }
};
int main() { return 42; }
