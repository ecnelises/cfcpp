/* cf-test
purpose = "Materialize members of an imported class template only when reflection needs their value or address."
clauses = ["module.reach", "temp.inst", "meta.reflection.extract", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/semantic_template_lists.cppm"]
*/
#include <meta>
import semantic_template_lists;
using namespace std::meta;
using B = Batch<40>;
static_assert(!has_template_arguments(^^B::shifted));
static_assert(extract<Point>(^^B::origin).x == 40);
constexpr auto shift = extract<Point (B::*)(int) const>(^^B::shifted);
int main() {
  B b{};
  auto p = (b.*shift)(2);
  return p.x + p.y;
}
