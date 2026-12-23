/* cf-test
purpose = "Exchange two references through the static swap member."
clauses = ["vector.bool"]
mode = "run"
result = 42
hosted = true
*/
#include <vector>
#include <type_traits>
int main() {
  std::vector<bool> a{1, 0};
  std::vector<bool>::swap(a[0], a[1]);
  return !a[0] && a[1] ? 42 : 1;
}
