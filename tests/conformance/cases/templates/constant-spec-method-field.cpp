/* cf-test
purpose = "An unevaluated non-static data member can supply a size of one."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<typename T> struct X {
  T a;
  int f() noexcept(sizeof(a)) { return 42; }
};
int main() { return noexcept(X<char>{}.f()) ? 42 : 1; }
