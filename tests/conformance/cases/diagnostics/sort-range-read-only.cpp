/* cf-test
purpose = "Exclude constant elements from the range overload."
clauses = ["sort", "alg.req.permutable"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <algorithm>
int main() {
  const int a[] = {42, 1};
  std::ranges::sort(a); // cf-fail
  return a[0];
}
