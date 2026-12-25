/* cf-test
purpose = "Use resolved type arguments in a static member function template and retain the member identity."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct A {
  template<class T> static constexpr T id(T n) { return n; }
};
constexpr auto a = substitute(^^A::id, {^^int});
static_assert(a == ^^A::id<int>);
int main() { return [:a:](42); }
