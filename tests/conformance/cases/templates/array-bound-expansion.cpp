/* cf-test
purpose = "Expand effects once in a discarded array type conversion"
clauses = ["expr.type.conv", "temp.variadic"]
mode = "run"
result = 42
*/
template<class... Ts> constexpr int sum(Ts... values) {
  int result = 0;
  using Discard = int[];
  (void)Discard{0, (result += values, 0)...};
  return result;
}
static_assert(sum() == 0 && sum(11, 22) == 33);
int main() { return sum(1, 2, 3, 36); }
