/* cf-test
purpose = "Forming a template-id through reflection does not choose a partial specialization before completion is required."
clauses = ["meta.reflection.substitute", "temp.inst"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T> struct Choice;
constexpr auto selected = substitute(^^Choice, {^^int *});
template<class X> struct Choice { int n = 0; };
template<class T> struct Choice<T *> { int n = 42; };
using Result = [:selected:];
static_assert(selected == ^^Choice<int *>);
int main() { return Result{}.n; }
