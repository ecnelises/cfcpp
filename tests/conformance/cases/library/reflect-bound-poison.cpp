/* cf-test
purpose = "Later overloads do not participate in substitution and cannot trigger nested instantiation errors."
clauses = ["meta.reflection.substitute", "meta.reflection.queries", "temp.deduct", "temp.constr.atomic"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> constexpr int pick(T) { return 42; }
constexpr auto chosen = ^^pick;
template<class T> struct Trap { static_assert(sizeof(T) == 0); };
template<class T> requires (sizeof(Trap<T>) > 0)
constexpr int pick(T*) { return 1; }
constexpr auto r = substitute(chosen, {^^int});
static_assert(template_of(r) == chosen);
int main() { return [:r:](0); }
