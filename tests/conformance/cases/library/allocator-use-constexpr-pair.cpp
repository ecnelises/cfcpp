/* cf-test
purpose = "Use both elements of a constructed pair in a constant expression."
clauses = ["allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
constexpr auto p =
    std::make_obj_using_allocator<std::pair<int, long>>(A{}, 20, 22);
static_assert(p.first + p.second == 42);
int main() { return p.first + p.second; }
