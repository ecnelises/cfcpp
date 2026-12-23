/* cf-test
purpose = "Construct an immovable mapped object in place from its own tuple."
clauses = ["map.modifiers","pairs.pair"]
mode = "run"
result = 42
hosted = true
*/
#include <map>
#include <utility>
#include <tuple>
struct X {
  int n;
  X(int x, int y) : n(x + y) {}
  X(const X &) = delete;
};
int main() {
  std::map<int, X> m;
  m.emplace(std::piecewise_construct, std::forward_as_tuple(1),
            std::forward_as_tuple(20, 22));
  return m.at(1).n;
}
