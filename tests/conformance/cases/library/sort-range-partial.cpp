/* cf-test
purpose = "Complete a partially sorted sequence without changing its selected prefix."
clauses = ["sort", "partial.sort"]
mode = "run"
result = 42
*/
#include <algorithm>
int main() {
  int a[55] = {};
  for (int i = 0; i < 55; ++i)
    a[i] = i * 37 % 55;
  std::partial_sort(a, a + 12, a + 55);
  for (int i = 0; i < 12; ++i)
    if (a[i] != i)
      return 1;
  for (int i = 12; i < 55; ++i)
    if (a[i] < 12)
      return 2;
  std::sort(a + 12, a + 55);
  return a[42];
}
