/* cf-test
purpose = "Use a static variable template's default argument and retain the supplied type."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.mem"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct A {
  template<class T, int N = 42> static constexpr int value = N;
};
constexpr auto r = substitute(^^A::value, {^^char});
static_assert(template_arguments_of(r)[0] == ^^char);
static_assert(template_arguments_of(r)[1] == reflect_constant(42));
int main() { return [:r:]; }
