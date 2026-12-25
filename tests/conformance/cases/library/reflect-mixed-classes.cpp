/* cf-test
purpose = "Reflect structural constant arguments as template parameter objects including their type."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Size { int bytes; };
template<class T, Size N> struct Packet { T bytes[N.bytes]; };
constexpr auto o = reflect_constant(Size{42});
constexpr auto r = substitute(^^Packet, {^^char, o});
static_assert(r == ^^Packet<char, Size{42}>);
static_assert(template_arguments_of(r)[1] == o);
int main() { return sizeof(typename [:r:]); }
