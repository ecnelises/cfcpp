/* cf-test
purpose = "Round-trip structural aggregate class non-type template parameters, including pointer fields bound to named global objects, through semantic module interfaces."
clauses = ["module.interface", "temp.arg.nontype"]
mode = "run"
result = 42
units = ["units/structural_templates.cppm"]
*/
import structural_templates;
#include <type_traits>
static_assert(std::is_same_v<BoundBox, Box<Point{20, 22}>>);
static_assert(std::is_same_v<BoundBox, BoxAlias<Point{20, 22}>>);
static_assert(std::is_same_v<BoundPtrBox, PtrBox<TaggedPtr{2, &base_counter}>>);
int main() { return read_boxes(BoundBox{}, BoundPtrBox{}); }
