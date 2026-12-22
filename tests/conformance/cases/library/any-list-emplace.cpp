/* cf-test
purpose = "The list emplace overload directly constructs the contained vector"
clauses = ["any.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
#include <vector>
int main() {
  std::any a;
  auto &v = a.emplace<std::vector<int>>({42});
  return v[0];
}
