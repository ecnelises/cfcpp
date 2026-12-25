/* cf-test
purpose = "Use the enclosing specialization in a member function's signature and default."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.mem"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> struct A {
  template<class U = T> static constexpr T add(U n) { return n + 1; }
};
constexpr auto r = substitute(^^A<int>::add, {});
static_assert(r == ^^A<int>::add<int>);
static_assert(template_arguments_of(r)[0] == ^^int);
int main() { return [:r:](41); }
