/* cf-test
purpose = "Preserve iterator, initializer list and range order through insertion."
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
  std::inplace_vector<int, 9> v{0, 42};
  int a[] = {1, 2};
  auto p = v.insert_range(v.begin() + 1, a);
  auto q = v.insert(p + 2, {3, 4});
  if (*q != 3)
    return 2;
  int b[] = {5, 6, 7};
  v.insert(v.end() - 1, b, b + 3);
  for (int i = 0; i < 8; ++i)
    if (v[i] != i)
      return 1;
  return v.back();
}
