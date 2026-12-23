/* cf-test
purpose = "Convert endpoints to a tuple of iterator and sentinel"
clauses = ["range.subrange.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
#include <tuple>
int main() {
  int a[]{40, 2};
  r::subrange s(a, a + 2);
  std::tuple<int *, int *> p = s;
  return *std::get<0>(p) + *(std::get<1>(p) - 1);
}
