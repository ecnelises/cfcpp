/* cf-test
purpose = "Every function_ref specialization models copyable"
clauses = ["func.wrap.ref.ctor","func.wrap.ref.inv"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
#include <concepts>
using F = std::function_ref<int(int)>;
static_assert(std::copyable<F>);
int main() { return 42; }
