/* cf-test
purpose = "Specialize an earlier member template chosen through an in-class reflection."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "class.mem.general"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
struct A {
  template<class T> static int pick(T x) { return x + 1; }
  static constexpr auto saved = ^^pick;
  template<class T> static int pick(T* x) { return *x - 1; }
};
constexpr auto r = substitute(A::saved, {^^int});
static_assert(template_of(r) == A::saved);
int main() { return [:r:](41); }
