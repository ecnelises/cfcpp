/* cf-test
purpose = "Check random access, borrowing, indexing and subtraction"
clauses = ["range.iota.iterator"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
namespace v = std::views;
using R = r::iota_view<int, int>;
static_assert(r::random_access_range<R>);
static_assert(r::common_range<R> && r::borrowed_range<R>);
int main() {
  R s(40, 42);
  return s[1] + (s.end() - s.begin() - 1);
}
