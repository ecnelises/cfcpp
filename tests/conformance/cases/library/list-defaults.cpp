/* cf-test
purpose = "Value-initialize nodes and replace them with copies."
clauses = ["list.cons"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> l(2);
  int n = l.front() + l.back();
  l.assign(3, 14);
  return n + l.front() * l.size();
}
