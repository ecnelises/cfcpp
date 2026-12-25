/* cf-test
purpose = "Preserve enumeration metadata across semantic module interfaces for C++26 reflection queries"
clauses = ["dcl.enum", "meta.reflection.member.queries", "meta.reflection.traits"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
units = ["units/enums.cppm"]
*/
#include <meta>
import enums;
using namespace std::meta;

static_assert(is_scoped_enum_type(^^Color));
static_assert(!is_scoped_enum_type(^^Mode));
static_assert(is_scoped_enum_type(^^Code));
static_assert(underlying_type(^^Color) == ^^unsigned char);
static_assert(underlying_type(^^Code) == ^^int);
static_assert(enumerators_of(^^Color).size() == 3);
static_assert(enumerators_of(^^Mode).size() == 2);
static_assert(extract<Color>(enumerators_of(^^Color)[2]) == Color::Blue);
static_assert(extract<Mode>(enumerators_of(^^Mode)[1]) == Safe);

int main() {
  Config cfg{};
  return score(Color::Green, Safe, cfg) +
         static_cast<int>(enumerators_of(^^Color).size()) +
         static_cast<int>(enumerators_of(^^Mode).size()) + 3;
}
