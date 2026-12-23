/* cf-test
purpose = "Pointer deduction preserves the noexcept function type"
clauses = ["func.wrap.ref.deduct","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
int add(int x) noexcept { return x + 1; }
int main() {
  std::function_ref f = &add;
  static_assert(
      std::is_same_v<decltype(f), std::function_ref<int(int) noexcept>>);
  return f(41);
}
