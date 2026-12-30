/* cf-test
purpose = "Reject a comparison that returns void."
clauses = ["sort", "alg.req.sortable"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <algorithm>
int main() {
  int a[] = {1, 2};
  std::ranges::sort(a, [](int, int) {}); // cf-fail
  return 1;
}
