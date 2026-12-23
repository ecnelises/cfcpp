/* cf-test
purpose = "Keep the end iterator on front erasure and preserve unaffected elements."
clauses = ["deque.modifiers"]
mode = "run"
result = 42
hosted = true
*/
#include <deque>
int main() {
  std::deque<int> d{1, 2, 42, 3, 4};
  auto p = d.begin() + 2;
  auto stop = d.end();
  d.pop_front();
  d.erase(d.begin());
  if (p != d.begin() || stop != d.end())
    return 1;
  d.erase(d.begin() + 1, d.end());
  return &*p == &d.front() ? *p : 2;
}
