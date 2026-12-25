/* cf-test
purpose = "Retain the reflected object for an lvalue reference argument in a function template."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.arg.nontype"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
int value = 40;
template<int& N> void inc() { ++N; }
constexpr auto r = substitute(^^inc, {^^value});
static_assert(template_arguments_of(r)[0] == reflect_object(value));
int main() {
  [:r:]();
  inc<value>();
  return value;
}
