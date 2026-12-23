/* cf-test
purpose = "Construct bool values from zero or one argument and insert a list."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector<bool> v;
  auto r = v.emplace_back();
  if (r)
    return 1;
  auto i = v.emplace(v.begin(), 7);
  v.insert(v.end(), {false, true});
  return v.size() == 4 && v.front() && !v[1] && !v[2] && v[3] ? 42 : 2;
}
