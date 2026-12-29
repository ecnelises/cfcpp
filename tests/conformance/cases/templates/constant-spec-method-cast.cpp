/* cf-test
purpose = "Permit an explicit conversion around a dependent size."
clauses = ["except.spec", "expr.const"]
mode = "run"
result = 42
*/
template<class T> struct X {
  int f() noexcept(static_cast<bool>(sizeof(T))) { return 42; }
};
int main() { return noexcept(X<int>{}.f()) ? 42 : 1; }
