/* cf-test
purpose = "Materialize the end iterator for an unsized sentinel."
clauses = ["sort", "iterator.concept.sentinel"]
mode = "run"
result = 42
*/
#include <algorithm>
struct End {
  int *last;
  friend bool operator==(int *p, End b) { return p == b.last; }
};
int main() {
  int a[41] = {};
  for (int i = 0; i < 41; ++i)
    a[i] = i * 23 % 41;
  auto it = std::ranges::sort(a, End{a + 41});
  if (it != a + 41)
    return 1;
  for (int i = 0; i < 41; ++i)
    if (a[i] != i)
      return 2;
  return 42;
}
