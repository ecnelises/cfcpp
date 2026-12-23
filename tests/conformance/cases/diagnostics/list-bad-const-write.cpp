/* cf-test
purpose = "Do not write to a list element through a const iterator."
clauses = ["list.overview"]
mode = "diagnose"
code = "E.type.modify"
*/
#include <list>
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
#include <memory>
int main() {
  std::list<int> l{42};
  auto i = l.cbegin();
  *i = 7; // cf-fail
}
