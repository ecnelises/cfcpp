/* cf-test
purpose = "Retain a member alias specialization even if its target ignores one argument."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.alias"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct Owner {
  template<class T, int N> using Keep = T;
};
constexpr auto r = substitute(^^Owner::Keep, {^^int, reflect_constant(42u)});
static_assert(dealias(r) == (^^int) && template_of(r) == ^^Owner::Keep);
static_assert(template_arguments_of(r)[0] == ^^int);
constexpr auto value = template_arguments_of(r)[1];
int main() { return [:value:]; }
