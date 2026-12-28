/* cf-test
purpose = "Preserve the referent when a dependent alias forwards a constant reference."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_reference.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_bound_reference;
int a = 42;
int b = 42;
static_assert(std::is_same_v<Alias<int, a>, Tag<int, a>> &&
              !std::is_same_v<Alias<int, a>, Tag<int, b>>);
int main() { return 42; }
