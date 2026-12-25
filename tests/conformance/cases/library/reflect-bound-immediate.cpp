/* cf-test
purpose = "A missing dependent result member is a failed substitution, followed by a valid query."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.deduct.general"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> typename T::type answer() { return 42; }
struct Good { using type = int; };
static_assert(!can_substitute(^^answer, {^^int}));
static_assert(can_substitute(^^answer, {^^Good}));
constexpr auto r = substitute(^^answer, {^^Good});
static_assert(template_of(r) == ^^answer);
int main() { return [:r:](); }
