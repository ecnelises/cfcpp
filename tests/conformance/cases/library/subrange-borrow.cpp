/* cf-test
purpose = "Distinguish owning temporaries from borrowed lvalues"
clauses = ["range.dangling","range.subrange.ctor"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
#include <vector>
using R = std::vector<int>;
static_assert(std::same_as<r::borrowed_subrange_t<R>, r::dangling>);
static_assert(!std::constructible_from<r::subrange<int *>, R>);
int main() {
  R v{40, 2};
  r::subrange s(v);
  return s.front() + s.back();
}
