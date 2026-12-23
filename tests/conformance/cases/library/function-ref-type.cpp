/* cf-test
purpose = "A function_ref specialization is trivially copyable without default construction"
clauses = ["func.wrap.ref.class"]
mode = "run"
result = 42
years = [26]
*/
#include <functional>
using F = std::function_ref<int(int)>;
static_assert(std::is_trivially_copyable_v<F>);
static_assert(!std::is_default_constructible_v<F>);
int main() { return 42; }
