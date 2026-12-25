/* cf-test
purpose = "Retain the identity of each mutable referent when reflecting a reference argument."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
int first = 40, second = 40;
template<int &N> struct Ref { static int &get() { return N; } };
constexpr auto r = substitute(^^Ref, {^^second});
static_assert(r == (^^Ref<second>) && r != ^^Ref<first>);
constexpr auto n = template_arguments_of(r)[0];
static_assert(n == reflect_object(second) && n != reflect_object(first));
static_assert(template_arguments_of(^^Ref<first>)[0] == reflect_object(first));
int main() {
  [:n:] += 2;
  return Ref<second>::get();
}
