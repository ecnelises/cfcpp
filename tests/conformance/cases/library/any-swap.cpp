/* cf-test
purpose = "The nonmember swap exchanges different contained types"
clauses = ["any.nonmembers","any.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <any>
int main() {
  std::any a = 42, b = 2.5;
  std::swap(a, b);
  return std::any_cast<int>(b);
}
