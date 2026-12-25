/* cf-test
purpose = "Preserve converted and omitted arguments on a written function template-id before a reflected cache hit."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.param"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, int N = 20, int M = N + 2>
constexpr int sum() { return N + M; }
constexpr auto written = ^^sum<long, 20u>;
static_assert(template_arguments_of(written)[1] == reflect_constant(20));
static_assert(template_arguments_of(written)[2] == reflect_constant(22));
constexpr auto r = substitute(^^sum, {^^long});
static_assert(r == written);
int main() { return [:r:](); }
