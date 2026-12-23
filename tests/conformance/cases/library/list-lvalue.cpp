/* cf-test
purpose = "Insert lvalues at the front, back and an iterator position."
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
  std::list<int> l;
  int a = 1, b = 20, c = 22;
  l.push_back(a);
  l.push_front(b);
  l.insert(l.end(), c);
  return l.front() + l.back();
}
