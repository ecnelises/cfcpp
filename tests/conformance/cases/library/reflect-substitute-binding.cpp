/* cf-test
purpose = "A reflection, an alias application and an ordinary class template-id share the primary and ordered type arguments."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "meta.reflection.result", "temp.alias", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T, class... Rest> struct Pack {
  T head;
  static constexpr int n = sizeof...(Rest);
};
template<class T> using Choice = Pack<T, const T, T *>;
constexpr auto id = substitute(^^Pack, {^^int, ^^const int, ^^int *});
static_assert(id == ^^Pack<int, const int, int *>);
static_assert(template_of(id) == ^^Pack);
static_assert(template_arguments_of(id)[1] == ^^const int);
using Reflected = [:id:];
int main() {
  Choice<int> a{40};
  Reflected &b = a;
  return b.head + b.n;
}
