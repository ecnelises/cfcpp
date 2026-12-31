/* cf-test
purpose = "Evaluate constant indirect calls and account for both exception specifications."
clauses = ["over.call.object", "expr.const", "expr.unary.noexcept"]
mode = "run"
result = 42
*/
constexpr int add(int x) noexcept { return x + 2; }
using Fn = int (*)(int) noexcept;
struct Task { constexpr operator Fn() const noexcept { return add; } };
struct Other { operator Fn() const { return add; } };
static_assert(noexcept(Task{}(40)));
static_assert(!noexcept(Other{}(40)));
static_assert(Task{}(40) == 42);
int main() { return Task{}(40); }
