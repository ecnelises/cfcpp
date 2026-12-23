/* cf-test
purpose = "Do not expose a size member on forward_list."
clauses = ["forward.list.syn"]
mode = "diagnose"
code = "E.lookup.member"
*/
#include <list>
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
int main() {
  std::forward_list<int> l{42};
  return l.size(); // cf-fail
}
