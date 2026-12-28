/* cf-test
purpose = "Validate an imported enum argument against an earlier type argument."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_enum.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_bound_enum;
static_assert(std::is_same_v<Answer, Key<E, E::answer>>);
int main() { return 42; }
