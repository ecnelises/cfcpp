/* cf-test
purpose = "Use proxy iterators with the ordinary sorting algorithm."
clauses = ["vector.bool","sort"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <algorithm>
int main() {
  std::vector<bool> v{1, 0, 1, 0};
  std::sort(v.begin(), v.end());
  return !v[0] && !v[1] && v[2] && v[3] ? 42 : 1;
}
