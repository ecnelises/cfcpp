/* cf-test
purpose = "Reach the provider's variable identity, value, type and source location through a direct and an indirect import."
clauses = ["module.reach", "expr.reflect", "meta.reflection.extract", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/counters.cppm", "units/counters_api.cppm", "units/counters_part.cppu"]
*/
#include <meta>
import counters;
import counters_api;
using namespace std::meta;
using Value = Batch<int, extract<int>(^^meter::limit)>;
static_assert(sizeof(Value) == sizeof(int) * 42);
static_assert(is_variable(^^meter::count));
static_assert(type_of(^^meter::limit) == ^^const int);
static_assert(source_location_of(^^meter::limit).line() == 11);
static_assert(extract<long long>(^^meter::minimum) == -3);
int main() { return meter::limit; }
