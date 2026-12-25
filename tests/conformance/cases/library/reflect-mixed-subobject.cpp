/* cf-test
purpose = "Preserve the displacement of a reflected array element bound to a reference parameter."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
int a[] = {40, 40};
template<int &N> using Ref = int;
constexpr auto r = substitute(^^Ref, {reflect_object(a[1])});
static_assert(r == (^^Ref<a[1]>) && r != ^^Ref<a[0]>);
constexpr auto n = template_arguments_of(r)[0];
static_assert(n == reflect_object(a[1]));
int main() { [:n:] += 2; return a[1]; }
