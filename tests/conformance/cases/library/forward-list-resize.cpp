/* cf-test
purpose = "Preserve the prefix when growing and shrinking a forward chain."
clauses = ["forward.list.modifiers"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.modifiers"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> l{20};
  int &x = l.front();
  l.resize(3, 22);
  l.resize(2);
  return std::distance(l.begin(), l.end()) == 2 && &x == &l.front()
             ? x + *std::next(l.begin())
             : 1;
}
