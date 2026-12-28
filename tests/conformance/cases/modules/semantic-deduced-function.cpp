/* cf-test
purpose = "Preserve the noexcept function pointer type in a concrete imported specialization."
clauses = ["module.import", "temp.arg.nontype", "temp.type"]
units = ["units/semantic_deduced_function.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_deduced_function;
static_assert(std::is_same_v<Fn, Tag<&f>>);
int main() { return 42; }
