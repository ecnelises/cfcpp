/* cf-test
purpose = "Resolve the address of a provider object through a bound pointer type."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_object.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_bound_object;
static_assert(std::is_same_v<Ref, Tag<int, &item>>);
int main() { return 42; }
