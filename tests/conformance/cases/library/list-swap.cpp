/* cf-test
purpose = "Follow a saved iterator across nonmember swap."
clauses = ["list.syn"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
int main() {
  std::list<int> a{20, 22}, b{5};
  auto i = a.begin();
  std::swap(a, b);
  return i == b.begin() && b.size() == 2 && a.size() == 1 ? *i + b.back() : 0;
}
