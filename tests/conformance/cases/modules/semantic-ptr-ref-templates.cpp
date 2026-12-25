/* cf-test
purpose = "Round-trip pointer and lvalue-reference non-type template parameters, nullptr defaults, and bound object specializations through semantic module interfaces."
clauses = ["module.interface", "temp.arg.nontype"]
mode = "run"
result = 42
units = ["units/ptr_ref_templates.cppm"]
*/
import ptr_ref_templates;
#include <type_traits>
static_assert(std::is_same_v<BoundPtr, PtrTag<&counter>>);
static_assert(std::is_same_v<NullPtr, PtrTag<nullptr>>);
static_assert(std::is_same_v<BoundRef, RefAlias<counter>>);
int main() { return read_tags(BoundPtr{}, BoundRef{}, NullPtr{}); }
