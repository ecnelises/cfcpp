/* cf-test
purpose = "Moving an engaged optional leaves the source engaged with its moved-from object."
clauses = ["optional.ctor","optional.assign","unique.ptr.single.asgn"]
mode = "run"
result = 42
hosted = true
*/
#include <optional>
#include <memory>
using O = std::optional<std::unique_ptr<int>>;
static_assert(!std::is_copy_constructible_v<O>);
static_assert(std::is_move_constructible_v<O>);
int main() {
    O x(std::make_unique<int>(42)), y;
    y = std::move(x);
    if (!x || *x || !y) return 1;
    O z = std::move(y);
    return y && !*y && z ? **z : 2;
}
