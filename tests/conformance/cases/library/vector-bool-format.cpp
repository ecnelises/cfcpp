/* cf-test
purpose = "Format a bit proxy using the textual and numeric bool specifications."
clauses = ["vector.bool","vector.bool.fmt"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <vector>
#include <type_traits>
#include <format>
int main() {
  std::vector<bool> v{1, 0};
  return std::format("{} {:d}", v[0], v[1]) == "true 0" ? 42 : 1;
}
