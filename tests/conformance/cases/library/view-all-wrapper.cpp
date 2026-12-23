/* cf-test
purpose = "Bind through a reference_wrapper conversion returning an lvalue"
clauses = ["range.ref.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
namespace r = std::ranges;
#include <functional>
#include <vector>
int main() {
  std::vector<int> v{40, 2};
  r::ref_view<std::vector<int>> r(std::ref(v));
  return r.front() + r.back();
}
