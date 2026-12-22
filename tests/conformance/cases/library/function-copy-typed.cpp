/* cf-test
purpose = "The nullptr_t constructor establishes the disengaged state"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.util"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  using F = std::copyable_function<int()>;
  F f{nullptr};
  return !f ? 42 : 0;
}
