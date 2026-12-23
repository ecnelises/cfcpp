/* cf-test
purpose = "Stable-sort immovable records and preserve their addresses."
clauses = ["list.ops"]
mode = "run"
result = 42
hosted = true
*/
#include <list>
#include <iterator>
#include <type_traits>
#include <utility>
struct X {
  int key, id;
  X(int k, int n) : key(k), id(n) {}
  X(const X &) = delete;
  X &operator=(const X &) = delete;
};
int main() {
  std::list<X> l;
  l.emplace_front(1, 22);
  l.emplace_front(2, 0);
  l.emplace_front(1, 20);
  auto p = l.begin();
  l.sort([](const X &a, const X &b) { return a.key < b.key; });
  return p == l.begin() && std::next(p)->id == 22 ? p->id + std::next(p)->id
                                                  : 1;
}
