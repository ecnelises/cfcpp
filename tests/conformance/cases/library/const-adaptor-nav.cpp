/* cf-test
purpose = "Access and navigate a const iterator through random-access operations"
clauses = ["const.iterators.ops"]
mode = "run"
result = 42
hosted = true
years = [23,26]
*/
#include <iterator>
constexpr int f() {
  int a[] = {20, 1, 22};
  auto i = std::make_const_iterator(a);
  auto j = std::make_const_sentinel(a + 3);
  auto x = i++;
  auto y = i--;
  i += 2;
  --i;
  i -= 1;
  return x == i && y == i + 1 && j - x == 3 && 1 + i < i + 2 && (i <=> j) < 0
             ? *i + i[2]
             : 0;
}
static_assert(f() == 42);
int main() { return f(); }
