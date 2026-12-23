/* cf-test
purpose = "Sort elements over non-contiguous random access iterators."
clauses = ["deque.overview","alg.sort"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
#include <algorithm>
int main() {
  std::deque<int> d{42, 12, 9, 22, 7};
  d.push_front(23);
  auto p = std::ranges::sort(d);
  return p == d.end() && d[0] == 7 && d[2] == 12 ? d.back() : 1;
}
