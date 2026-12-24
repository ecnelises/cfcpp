/* cf-test
purpose = "Enumerate a function parameter pack of different array lengths"
clauses = ["stmt.expand", "temp.variadic"]
mode = "run"
result = 42
years = [26]
*/
template <typename... T> consteval int first(const T &...x) {
  int sum = 0;
  template for (auto const &c : {x...}) { sum += c[0]; }
  return sum;
}
constexpr int a[] = {20, 1}, b[] = {22, 1, 2, 3};
static_assert(first(a, b) == 42);
int main() { return first(a, b); }
