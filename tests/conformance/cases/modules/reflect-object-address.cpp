/* cf-test
purpose = "Extract the address of a reflected imported reference and read the bound object through it."
clauses = ["module.reach", "meta.reflection.extract", "expr.const"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/addresses.cppm"]
*/
#include <meta>
import addresses;
using namespace std::meta;
constexpr auto &object = extract<const int&>(^^start);
static_assert(&object == &values[0]);
static_assert(extract<int>(^^length) == 2);
int main() { return object + tail.first[1] + length; }
