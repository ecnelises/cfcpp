/* cf-test
purpose = "Copy owning strings independently and transfer long values by move assignment."
clauses = ["inplace.vector.cons"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = {__cpp_lib_inplace_vector = 202603}
*/
#include <inplace_vector>
#include <type_traits>
#include <utility>
#include <string>
int main() {
  std::inplace_vector<std::string, 3> v{
      "hello", "a very long message to force allocation"};
  auto y = v;
  v[1] = "";
  if (y[1].empty())
    return 1;
  v = std::move(y);
  return v[0] == "hello" && !v[1].empty() ? 42 : 2;
}
