/* cf-test
purpose = "Remove matching values and predicate matches and report counts."
clauses = ["deque.erasure"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d{20, 7, 1, 22, 7};
  auto n = std::erase(d, 7);
  auto m = std::erase_if(d, [](int x) { return x % 2; });
  return n == 2 && m == 1 && d.size() == 2 ? d[0] + d[1] : 1;
}
