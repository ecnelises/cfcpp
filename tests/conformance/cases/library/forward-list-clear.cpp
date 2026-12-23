/* cf-test
purpose = "Reuse an empty forward list after clearing all nodes."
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
  std::forward_list<int> l{1, 2, 3};
  l.clear();
  if (!l.empty() || l.begin() != l.end() || l.max_size() < 42)
    return 1;
  l.push_front(42);
  return l.front();
}
