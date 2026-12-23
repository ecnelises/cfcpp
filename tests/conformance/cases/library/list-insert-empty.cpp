/* cf-test
purpose = "Return the original position when inserting zero elements."
clauses = ["list.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{42};
  auto i = l.insert(l.cbegin(), 0, 1);
  return i == l.begin() ? *i : 0;
}
