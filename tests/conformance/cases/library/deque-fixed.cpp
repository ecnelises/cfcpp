/* cf-test
purpose = "Construct non-movable values at either endpoint without relocating older elements."
clauses = ["deque.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
struct Fixed {
  int v;
  explicit Fixed(int x) : v(x) {}
  Fixed(const Fixed &) = delete;
  Fixed(Fixed &&) = delete;
};
int main() {
  std::deque<Fixed> d;
  Fixed &f = d.emplace_front(42);
  d.emplace_back(2);
  d.emplace_front(0);
  return &f == &d[1] ? f.v : 1;
}
