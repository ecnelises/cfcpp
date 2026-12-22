/* cf-test
purpose = "A default constructed wrapper compares equal to nullptr"
clauses = ["func.wrap.move.ctor","func.wrap.move.util"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <functional>
int main() {
  std::move_only_function<void()> f;
  return !f && f == nullptr ? 42 : 0;
}
