/* cf-test
purpose = "A member class template can use a type from its enclosing class as a default."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.mem"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct A {
  using Element = int;
  template<class T = Element> struct Holder { T member; };
};
constexpr auto r = substitute(^^A::Holder, {});
static_assert(r == ^^A::Holder<int>);
static_assert(template_arguments_of(r)[0] == ^^int);
int main() { return typename [:r:]{42}.member; }
