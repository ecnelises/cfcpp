/* cf-test
purpose = "Check the constraints and the class-key of a forward-declared union template without computing its size."
clauses = ["module.interface", "module.import", "temp.inst"]
units = ["units/semantic_opaque_union.cppm"]
mode = "run"
result = 42
*/
#include <type_traits>
import semantic_opaque_union;
static_assert(Allowed<int> && !Allowed<char> && !Sized<int>);
static_assert(std::is_union_v<Token<int>>);
int main() { return 42; }
