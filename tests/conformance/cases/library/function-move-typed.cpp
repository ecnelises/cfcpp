/* cf-test
purpose = "The nullptr_t constructor establishes the disengaged state"
clauses = ["func.wrap.move.ctor","func.wrap.move.util"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int main() {
  using F = std::move_only_function<int()>;
  F f{nullptr};
  return !f ? 42 : 0;
}
