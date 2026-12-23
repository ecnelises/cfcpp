/* cf-test
purpose = "Reject construction from a temporary owning range"
clauses = ["range.subrange.ctor"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <ranges>
namespace r = std::ranges;
#include <vector>
int main() {
  r::subrange<int *> s(std::vector<int>{1, 2}); // cf-fail
  return 0;
}
