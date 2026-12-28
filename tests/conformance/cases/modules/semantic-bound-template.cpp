/* cf-test
purpose = "Apply a typed null pointer to a dependent class specialization in an imported alias."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_template.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_bound_template;
static_assert(std::is_same_v<Ptr<int>, Tag<int, nullptr>>);
int main() { return 42; }
