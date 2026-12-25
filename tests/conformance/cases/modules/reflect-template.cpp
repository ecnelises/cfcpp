/* cf-test
purpose = "Read generated fields in an imported template using an unexported helper"
clauses = ["module.import", "module.reach", "meta.reflection.define.aggregate", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/generated.cppm"]
*/
import generated;
constexpr Row r{20, 21};
static_assert(total(r) == 42);
int main() { return total(Row{.key = 10, .value = 31}); }
