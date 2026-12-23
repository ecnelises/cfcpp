/* cf-test
purpose = "Preserve outstanding references and iterators on container swap."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
#include <utility>
int main() {
  std::vector<bool> a{1, 0};
  std::vector<bool> b{0};
  auto r = a[1];
  auto p = b.begin();
  std::swap(a, b);
  r = true;
  *p = true;
  return p == a.begin() && a[0] && b[1] ? 42 : 1;
}
