/* cf-test
purpose = "Sort a subrange of a non-contiguous random-access container."
clauses = ["sort", "deque"]
mode = "run"
result = 42
*/
#include <algorithm>
#include <deque>
int main() {
  std::deque<int> a;
  for (int i = 0; i < 157; ++i)
    a.push_front(i * 37 % 157);
  std::sort(a.begin() + 1, a.end() - 1);
  if (a.front() != 156 * 37 % 157 || a.back() != 0)
    return 1;
  for (int i = 2; i < 156; ++i)
    if (a[i] <= a[i - 1])
      return 2;
  return 42;
}
