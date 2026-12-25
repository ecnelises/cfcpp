/* cf-test
purpose = "Probe invalid element types and bounds before forming a reflected array alias with defaults"
clauses = ["temp.alias", "dcl.array", "meta.reflection.substitute", "meta.reflection.queries"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
template<class T,int N,int M=N+1> using Grid=T[M][N];
static_assert(!can_substitute(^^Grid,{^^void,reflect_constant(2)}));
static_assert(!can_substitute(^^Grid,{^^int,reflect_constant(0)}));
static_assert(!can_substitute(^^Grid,{^^int,reflect_constant(-1)}));
constexpr auto grid=substitute(^^Grid,{^^char,reflect_constant(6)});
static_assert(template_arguments_of(grid)[2]==reflect_constant(7));
int main(){return sizeof(typename [:grid:]);}
