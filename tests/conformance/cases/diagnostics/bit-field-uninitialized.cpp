/* cf-test
purpose = "An uninitialized adjacent field cannot be read in a constant expression."
clauses = ["class.bit","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct S {
  unsigned x : 3;
  unsigned y : 5;
};
constexpr int f() {
  S s;
  s.x = 2;
  return s.y; // cf-fail
}
static_assert(f() == 0);
