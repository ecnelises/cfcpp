/* cf-test
purpose = "The nested result_type names the signature return type"
clauses = ["func.wrap.copy.class"]
mode = "run"
result = 42
hosted = true
years = [26]
*/
#include <functional>
using F = std::copyable_function<int(int)>;
static_assert(std::is_same_v<F::result_type, int>);
int main() { return 42; }
