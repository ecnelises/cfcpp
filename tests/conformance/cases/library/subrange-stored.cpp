/* cf-test
purpose = "Update a stored length after advancing in both directions"
clauses = ["range.subrange.access"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
struct End {
  int *p;
  friend constexpr bool operator==(int *i, End e) { return i == e.p; }
};
constexpr int test() {
  int a[]{3, 39, 40};
  r::subrange s(a, End{a + 3}, 3u);
  s.advance(2);
  s.advance(-1);
  return s.front() + s.size() + s.next().size();
}
static_assert(test() == 42);
int main() { return test(); }
