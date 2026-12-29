/* cf-test
purpose = "A static member selected through an injected name can narrow to bool."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<class T> struct X {
  static constexpr int q = sizeof(T);
  int f() const noexcept(X::q); // cf-fail
};
int main() { return noexcept(X<int>{}.f()) ? 42 : 1; }
