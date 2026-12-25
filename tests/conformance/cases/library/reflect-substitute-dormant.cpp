/* cf-test
purpose = "Checking if a class template accepts a type does not instantiate a dormant ill-formed definition."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> struct Deferred {
  static_assert(sizeof(T) == 0);
};
static_assert(can_substitute(^^Deferred, {^^int}));
constexpr auto id = substitute(^^Deferred, {^^int});
static_assert(template_of(id) == ^^Deferred);
int main() { return 42; }
