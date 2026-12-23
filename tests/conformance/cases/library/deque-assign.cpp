/* cf-test
purpose = "Replace contents by copies, moves, counts and lists and exchange containers."
clauses = ["deque.cons","sequence.reqmts"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> a{1, 2, 3};
  std::deque<int> b;
  b = a;
  a.assign(3, 42);
  b = static_cast<std::deque<int> &&>(a);
  a = {1, 2};
  std::swap(a, b);
  return b.size() == 2 && a.size() == 3 ? a.back() : 1;
}
