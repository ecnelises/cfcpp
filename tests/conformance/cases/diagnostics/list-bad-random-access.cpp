/* cf-test
purpose = "Do not provide a random access subscript on list."
clauses = ["list.overview"]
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
  std::list<int> l{42};
  return l[0]; // cf-fail
}
