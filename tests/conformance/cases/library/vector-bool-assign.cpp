/* cf-test
purpose = "Replace, clear, pop and reuse a packed vector with a shorter list."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector<bool> v{true, false};
  v = {false, true, true};
  v.assign(65, true);
  v.pop_back();
  v.push_back(false);
  if (!v[63] || v[64])
    return 1;
  v.clear();
  v.assign({true, false});
  return v.front() && !v.back() ? 42 : 2;
}
