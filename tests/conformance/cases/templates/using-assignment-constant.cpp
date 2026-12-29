/* cf-test
purpose = "Evaluate base assignment both at compile time and at run time."
clauses = ["temp.inst", "expr.const"]
mode = "run"
result = 42
*/
struct Base {
  int n;
};
struct D : Base {
  using Base::operator=;
  int extra;
};
constexpr int value() {
  D d{{1}, 2};
  d = Base{40};
  return d.n + d.extra;
}
static_assert(value() == 42);
int main() { return value(); }
