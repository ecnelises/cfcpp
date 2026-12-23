/* cf-test
purpose = "Preserve member pointer selectors in a constant global image."
clauses = ["class.union.anon","expr.mptr.oper"]
mode = "run"
result = 42
*/
struct S {
  union {
    int i;
    int n;
  };
  int h;
};
constexpr auto p = &S::n;
constexpr S v{.n = 40, .h = 2};
static_assert(v.*p == 40);
int main() {
  auto r = p;
  return v.*r + v.h;
}
