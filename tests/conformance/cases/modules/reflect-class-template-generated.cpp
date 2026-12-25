/* cf-test
purpose = "Bind a reflected aggregate as a class template default, then reflect on the specialization and use the generated fields."
clauses = ["module.import", "module.reach", "temp.inst", "meta.reflection.substitute", "meta.reflection.define.aggregate"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/parcels.cppm", "units/parcel_api.cppm", "units/parcel_row.cppm"]
*/
#include <meta>
import parcel_row;
using namespace std::meta;
constexpr auto result = substitute(^^Indexed, {});
static_assert(result == ^^Indexed<Entry>);
static_assert(template_of(result) == ^^Indexed);
static_assert(template_arguments_of(result)[0] == ^^Entry);
using Index = [:result:];
int main() {
  Index item{{{12, 30}}};
  return item.data.value.key + item.data.value.value;
}
