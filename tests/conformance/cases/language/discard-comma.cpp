/* cf-test
purpose = "Avoid a load on the left of a built-in comma while preserving its effects and result category."
clauses = ["expr.context", "expr.comma"]
mode = "run"
result = 42
*/
struct A {
  int y;
};
constexpr int test() {
  int a[4];
  int i = 0;
  int &r = (a[i++], a[2]);
  r = 21;
  A result = (a[i++], A{r});
  return i * result.y;
}
static_assert(test() == 42);
int main() { return test(); }
