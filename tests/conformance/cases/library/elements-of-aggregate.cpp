/* cf-test
purpose = "Initialize an explicitly specialized elements_of aggregate."
clauses = ["range.elementsof"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <ranges>
int main() {
  int x[] = {42};
  std::ranges::elements_of<int(&)[1]> e{x};
  return e.range[0];
}
