/* cf-test
purpose = "Reflect on imported templates parameterized by integral and bool values."
clauses = ["meta.reflection.substitute", "module.import"]
mode = "run"
result = 42
years = [26]
units = ["units/integral_templates.cppm"]
*/
#include <meta>
import integral_templates;

using namespace std::meta;
constexpr auto b = substitute(^^itpl::Block, {^^char, reflect_constant(4u)});
static_assert(template_of(b) == ^^itpl::Block);
static_assert(template_arguments_of(b).size() == 3);
static_assert(extract<bool>(template_arguments_of(b)[2]) == true);
constexpr auto m = substitute(^^itpl::Matrix, {^^char, reflect_constant(40UL)});
static_assert(size_of(dealias(m)) == 42);

int main() {
  return (extract<bool>(template_arguments_of(b)[2]) &&
          size_of(dealias(m)) == 42)
             ? 42
             : 1;
}
