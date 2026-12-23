/* cf-test
purpose = "Insert after the predecessor and traverse to the next element."
clauses = ["forward.list.iter"]
mode = "run"
result = 42
hosted = true
[cxx20]
clauses = ["forwardlist.iter"]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> l;
  auto i = l.insert_after(l.before_begin(), 20);
  l.emplace_after(i, 22);
  return *i + *std::next(i);
}
