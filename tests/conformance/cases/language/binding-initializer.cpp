/* cf-test
purpose = "A qualified outer object is still visible and a range binding takes effect after its range initializer."
clauses = ["dcl.struct.bind", "basic.scope.pdecl", "stmt.ranged"]
mode = "run"
result = 42
*/
struct Pair { int left, right; };
Pair values[] = {{17, 25}};
int main() {
  auto [values, other] = ::values[0];
  int total = values + other;
  for (auto [values, second] : ::values)
    if (values + second != total) return 0;
  auto &items = ::values;
  for (auto [items, second] : items)
    if (items + second != total) return 0;
  return total;
}
