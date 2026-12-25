/* cf-test
purpose = "Keep imported aliases distinct when they share a type across module owners."
clauses = ["expr.reflect", "meta.reflection.queries", "module.import", "module.reach"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/alias_origin.cppm", "units/alias_forward.cppm"]
*/
#include <meta>
import alias_forward;
using namespace std::meta;
using numbers::Current;
static_assert(^^numbers::Index != ^^numbers::Offset);
static_assert(^^numbers::Current != ^^numbers::Index);
static_assert(is_same_type(^^numbers::Index, ^^numbers::Current));
static_assert(dealias(^^numbers::Pointer) == ^^const int *);
int main() { Current x = 42; return numbers::at(&x); }
