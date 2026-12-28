/* cf-test
purpose = "A requires-expression in a member body still expands all local parameters."
clauses = ["temp.variadic", "expr.prim.req"]
mode = "diagnose"
code = "E.static_assert"
*/
struct S {};
template<class... Ts> struct X {
  static constexpr bool test() { return true; }
  void f() const {
    static_assert(test() && requires(Ts... args) { (args + ...); }); // cf-fail
  }
};
int main() {
  X<int, S>{}.f();
  return 0;
}
