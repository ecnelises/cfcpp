/* cf-test
purpose = "Exclude a forward-only range from ranges sort."
clauses = ["sort", "iterator.concept.random.access"]
mode = "diagnose"
code = "E.overload.none"
*/
#include <algorithm>
#include <forward_list>
int main() {
  std::forward_list<int> a = {42, 1};
  std::ranges::sort(a); // cf-fail
  return a.front();
}
