/* cf-test
purpose = "Do not provide bidirectional decrement on a forward iterator."
clauses = ["forward.list.syn"]
mode = "diagnose"
code = "E.sema"
*/
#include <list>
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
int main() {
  std::forward_list<int> l{42};
  auto i = l.begin();
  --i; // cf-fail
}
