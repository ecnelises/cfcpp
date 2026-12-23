/* cf-test
purpose = "Value initialize a default subrange of pointers"
clauses = ["range.subrange.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
int main() {
  r::subrange<int *> s;
  return s.empty() ? 42 : 0;
}
