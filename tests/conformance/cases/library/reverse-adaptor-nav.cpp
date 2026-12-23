/* cf-test
purpose = "Track the base through pre and post increments and random access"
clauses = ["reverse.iter.nav","reverse.iter.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
constexpr int run() {
  int a[] = {1, 2, 5, 39};
  auto r = std::make_reverse_iterator(a + 4);
  auto p = r++;
  int sum = *p;
  auto q = r--;
  if (*q != 5 || r != p)
    return 0;
  r += 2;
  sum += *r;
  --r;
  r -= 1;
  return sum + (r + 3)[0];
}
static_assert(run() == 42);
int main() { return run(); }
