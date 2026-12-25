/* cf-test
purpose = "Inspect imported non-integral constant template arguments through C++26 reflection"
clauses = ["temp.arg.nontype", "meta.reflection.substitute", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/nonintegral.cppm"]
*/
#include <meta>
import nonintegral;
using namespace std::meta;

static_assert(template_of(dealias(^^HighBadge)) == ^^Badge);
static_assert(extract<Level>(template_arguments_of(dealias(^^HighBadge))[0]) ==
              Level::High);
static_assert(extract<decltype(nullptr)>(
                  template_arguments_of(dealias(^^DefaultNull))[0]) == nullptr);
static_assert(extract<double>(template_arguments_of(dealias(^^PosZero))[0]) ==
              0.0);
static_assert(extract<double>(template_arguments_of(dealias(^^NegZero))[0]) ==
              -0.0);
static_assert(dealias(^^PosZero) != dealias(^^NegZero));

int main() {
  HighBadge h{};
  Badge<> l{};
  return static_cast<int>(h.level) + static_cast<int>(l.level) + 2;
}
