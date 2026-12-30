/* cf-test
purpose = "Apply the opposite ordering after completing heap sort."
clauses = ["sort", "sort.heap"]
mode = "run"
result = 42
*/
#include <algorithm>
int main() {
  int a[55] = {};
  for (int i = 0; i < 55; ++i)
    a[i] = i * 37 % 55;
  std::ranges::make_heap(a);
  std::ranges::sort_heap(a);
  for (int i = 0; i < 55; ++i)
    if (a[i] != i)
      return 1;
  std::ranges::sort(a, std::ranges::greater{});
  return a[12];
}
