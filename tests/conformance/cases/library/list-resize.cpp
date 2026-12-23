/* cf-test
purpose = "Grow with copies and shrink without moving the prefix."
clauses = ["list.capacity"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l{20};
  int &x = l.front();
  l.resize(3, 22);
  l.resize(2);
  return &x == &l.front() && l.size() == 2 ? x + l.back() : 0;
}
