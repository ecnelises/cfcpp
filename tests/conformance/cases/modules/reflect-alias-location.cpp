/* cf-test
purpose = "An imported alias retains the location of its declaration in the provider."
clauses = ["expr.reflect", "meta.reflection.names", "module.import", "module.reach"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/alias_origin.cppm", "units/alias_forward.cppm"]
*/
#include <meta>
import alias_forward;
using namespace std::meta;
static_assert(source_location_of(^^numbers::Offset).line() == 5);
static_assert(source_location_of(^^numbers::Current).line() == 4);
int main() { return numbers::twice(21); }
