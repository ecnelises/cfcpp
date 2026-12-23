/* cf-test
purpose = "Assign through a const-qualified reference proxy in C++23."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector<bool> v = {false, true};
  const auto r = v[0];
  r = true;
  return v[0] && v[1] ? 42 : 1;
}
