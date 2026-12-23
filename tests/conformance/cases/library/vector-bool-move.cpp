/* cf-test
purpose = "Move packed storage without sharing bits with an earlier copy."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <utility>
int main() {
  std::vector<bool> v{1, 0, 1};
  std::vector<bool> x = v;
  x.flip();
  auto y = std::move(x);
  x.push_back(true);
  v = std::move(y);
  return v.size() == 3 && !v[0] && v[1] && !v[2] && x[0] ? 42 : 1;
}
