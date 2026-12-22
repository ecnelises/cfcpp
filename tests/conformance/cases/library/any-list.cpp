/* cf-test
purpose = "An in-place constructor forwards a list to the contained vector"
clauses = ["any.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
#include <vector>
int main() {
  std::any a(std::in_place_type<std::vector<int>>, {40, 2});
  auto &v = std::any_cast<std::vector<int> &>(a);
  return v[0] + v[1];
}
