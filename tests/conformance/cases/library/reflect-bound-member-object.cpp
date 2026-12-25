/* cf-test
purpose = "Apply a nonstatic function template to an object after resolving its specialization."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.mem"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct A {
  int base;
  template<class T> constexpr int add(T n) const { return base + n; }
};
constexpr auto r = substitute(^^A::add, {^^int});
static_assert(r == ^^A::add<int>);
int main() { return A{20}.[:r:](22); }
