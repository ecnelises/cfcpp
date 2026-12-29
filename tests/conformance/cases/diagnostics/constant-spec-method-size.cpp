/* cf-test
purpose = "A dependent sizeof operand can require a narrowing conversion."
clauses = ["except.spec", "expr.const"]
mode = "diagnose"
code = "E.init.narrowing"
*/
template<class T> struct X {
  int f() const noexcept(sizeof(T)); // cf-fail
};
int main() { return noexcept(X<int>{}.f()) ? 42 : 1; }
