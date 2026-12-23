/* cf-test
purpose = "Erase selected elements and return the number removed."
clauses = ["forward.list.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::forward_list<int> l{20, 11, 22, 1};
  auto n = std::erase_if(l, [](const int &x) { return x < 20; });
  return n == 2 ? l.front() + *std::next(l.begin()) : 1;
}
