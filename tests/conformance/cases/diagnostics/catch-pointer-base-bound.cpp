/* cf-test
purpose = "A base pointer caught from the first derived object is bounded by that single subobject."
clauses = ["except.handle", "conv.ptr", "expr.add", "expr.const"]
years = [26]
mode = "diagnose"
code = "E.constexpr"
*/
struct B {
  int n = 42;
};
struct D : B {};
constexpr int probe() {
  D a[2]{};
  try {
    throw a;
  } catch (B *p) {
    return p[1].n; // cf-fail
  }
  return 0;
}
static_assert(probe() == 42);
int main() { return 42; }
