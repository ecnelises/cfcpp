/* cf-test
purpose = "Order category objects by the total order on their addresses."
clauses = ["syserr.errcat.nonvirtuals"]
mode = "run"
result = 42
hosted = true
*/
#include <system_error>
#include <string>
int main() {
  auto &g = std::generic_category();
  auto &s = std::system_category();
  return (g < s) != (s < g) && ((g <=> g) == 0) &&
                 (g <=> s) == std::compare_three_way{}(&g, &s)
             ? 42
             : 1;
}
