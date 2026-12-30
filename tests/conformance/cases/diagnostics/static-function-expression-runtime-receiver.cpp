/* cf-test
purpose = "Reject a constant expression with a non-constant object evaluation before pointer decay."
clauses = ["expr.ref", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct Base {};
struct A : Base {
  static constexpr int f(int x) { return x + 1; }
};
int seen;
A global;
A &get() {
  ++seen;
  return global;
}
constexpr int bad() {
  auto cb = get().f; // cf-fail
  return cb(41);
}
static_assert(bad() == 42);
int main() { return bad(); }
