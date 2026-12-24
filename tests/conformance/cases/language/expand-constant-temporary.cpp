/* cf-test
purpose = "Extend the lifetime of a constant record for its element references"
clauses = ["stmt.expand", "expr.const.init"]
mode = "run"
result = 42
years = [26]
*/
struct S {
  int a, b;
};
constexpr S f() {
  if consteval {
    return {20, 22};
  } else {
    return {0, 0};
  }
}
int main() {
  int n = 0;
  template for (constexpr auto const &v : f()) { n += v; }
  return n;
}
