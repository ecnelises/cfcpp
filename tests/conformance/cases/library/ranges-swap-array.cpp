/* cf-test
purpose = "Array exchange visits each corresponding element"
clauses = ["concept.swappable"]
mode = "run"
result = 42
hosted = true
*/
#include <concepts>
int main() {
  int a[2] = {1, 2}, b[2] = {41, 42};
  std::ranges::swap(a, b);
  return a[1];
}
