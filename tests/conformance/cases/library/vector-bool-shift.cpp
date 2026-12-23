/* cf-test
purpose = "Insert and erase two bits across a storage word boundary."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector<bool> v(63, true);
  v.push_back(false);
  v.push_back(true);
  auto p = v.insert(v.begin() + 63, 2, true);
  if (p != v.begin() + 63 || !p[1] || p[2] || !p[3])
    return 1;
  p = v.erase(p, p + 2);
  return p == v.begin() + 63 && !*p && p[1] && v.size() == 65 ? 42 : 2;
}
