/* cf-test
purpose = "Use the default erase value type for a braced argument."
clauses = ["forward.list.erasure"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <forward_list>
#include <iterator>
#include <type_traits>
#include <utility>
struct X {
  int n;
  bool operator==(const X &) const = default;
};
int main() {
  std::forward_list<X> l{{20}, {1}, {22}};
  auto n = std::erase(l, {1});
  return n == 1 ? l.front().n + std::next(l.begin())->n : 1;
}
