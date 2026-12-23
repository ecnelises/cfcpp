/* cf-test
purpose = "Forward an aliased argument to positional emplacement."
clauses = ["inplace.vector.modifiers"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
int main() {
  std::inplace_vector<int, 7> v{40, 2};
  auto it = v.emplace(v.begin(), v.back());
  if (*it != 2 || v.size() != 3)
    return 1;
  auto e = v.insert(v.end(), 0, v.front());
  return e == v.end() ? v[0] + v[1] : 2;
}
