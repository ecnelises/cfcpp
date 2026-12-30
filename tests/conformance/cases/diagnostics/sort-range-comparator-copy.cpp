/* cf-test
purpose = "Reject a non-copyable comparison object in ranges sort."
clauses = ["sort", "alg.req.sortable"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <algorithm>
struct C {
  C() = default;
  C(const C &) = delete;
  bool operator()(int a, int b) const { return a < b; }
};
int main() {
  int a[] = {2, 42};
  std::ranges::sort(a, C{}); // cf-fail
  return a[1];
}
