/* cf-test
purpose = "Restore the empty sentinel and accept a new element."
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
  std::list<int> l{1, 2, 3};
  l.clear();
  if (!l.empty() || l.begin() != l.end() || l.size() != 0 || l.max_size() < 42)
    return 1;
  l.push_back(42);
  return l.front();
}
