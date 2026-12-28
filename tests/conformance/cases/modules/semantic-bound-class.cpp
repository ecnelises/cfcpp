/* cf-test
purpose = "Reconstruct a structural constant with its type bound by an earlier template argument."
clauses = ["module.import", "temp.param", "temp.arg.nontype"]
units = ["units/semantic_bound_class.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_bound_class;
static_assert(std::is_same_v<Answer, Marker<Point, Point{40, 2}>>);
int main() { return 42; }
