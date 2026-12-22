/* cf-test
purpose = "A braced list selects the initializer_list make_any overload"
clauses = ["any.nonmembers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
#include <vector>
int main() {
  auto a = std::make_any<std::vector<int>>({20, 22});
  auto &v = std::any_cast<std::vector<int> &>(a);
  return v[0] + v[1];
}
