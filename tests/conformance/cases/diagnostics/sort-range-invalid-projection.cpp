/* cf-test
purpose = "Reject a member projection unrelated to the input type."
clauses = ["sort", "alg.req.sortable"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <algorithm>
struct X {
  int data;
};
int main() {
  int a[] = {2, 42};
  std::ranges::sort(a, {}, &X::data); // cf-fail
  return a[1];
}
