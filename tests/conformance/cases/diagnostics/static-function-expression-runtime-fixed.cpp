/* cf-test
purpose = "Reject a non-constant receiver in a typed static function pointer initializer."
clauses = ["expr.const", "expr.ref"]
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
  int (*cb)(int) = get().f; // cf-fail
  return cb(41);
}
static_assert(bad() == 42);
int main() { return bad(); }
