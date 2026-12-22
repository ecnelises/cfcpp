/* cf-test
purpose = "A default constructed wrapper compares equal to nullptr"
clauses = ["func.wrap.copy.ctor","func.wrap.copy.util"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
int main() {
  std::copyable_function<void()> f;
  return !f && f == nullptr ? 42 : 0;
}
