/* cf-test
purpose = "A reflected signature with a known return type does not require a dormant function body."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.inst"]
mode = "constexpr"
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> int dormant(T value) {
  static_assert(sizeof(T) == 0);
  return value;
}
static_assert(can_substitute(^^dormant, {^^int}));
constexpr auto r = substitute(^^dormant, {^^int});
static_assert(template_of(r) == ^^dormant);
static_assert(template_arguments_of(r)[0] == ^^int);
