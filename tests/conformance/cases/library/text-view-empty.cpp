/* cf-test
purpose = "Default views retain the null data pointer for an empty substring."
clauses = ["string.view.cons","string.view.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <string_view>
int main() {
  std::string_view v;
  return v.empty() && v.begin() == v.end() && v.substr().data() == nullptr &&
                 v.copy(nullptr, 0) == 0
             ? 42
             : 1;
}
