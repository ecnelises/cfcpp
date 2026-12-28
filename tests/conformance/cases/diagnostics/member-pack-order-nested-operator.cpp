/* cf-test
purpose = "An unavailable operator in a nested fold makes its enclosing requirement false."
clauses = ["temp.variadic", "expr.prim.req"]
mode = "diagnose"
code = "E.overload.none"
*/
struct S {};
template<class... Ts> struct X {
  void f() const
    requires requires(Ts... args) { (args + ...); }
  {}
};
int main() {
  X<int, S>{}.f(); // cf-fail
  return 0;
}
