/* cf-test
purpose = "Construct an ordinary scalar with the allocator ignored."
clauses = ["allocator.uses.construction"]
mode = "run"
result = 42
hosted = true
*/
#include <memory>
#include <tuple>
#include <utility>
using A = std::allocator<int>;
int main() { return std::make_obj_using_allocator<int>(A{}, 42); }
