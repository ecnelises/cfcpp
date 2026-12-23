/* cf-test
purpose = "Remove cv-qualification from the original object, including through arrays."
clauses = ["expr.const.cast", "conv.qual"]
mode = "run"
result = 42
*/
struct X {
  int n;
};
constexpr int check() {
  int a[] = {1, 2};
  const int(&c)[2] = a;
  auto &b = const_cast<int(&)[2]>(c);
  b[1] = 40;
  const X &&v = const_cast<const X &&>(X{2});
  return c[1] + v.n;
}
static_assert(check() == 42);
int main() { return check(); }
