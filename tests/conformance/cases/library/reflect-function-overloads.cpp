/* cf-test
purpose = "Reflect each overload through a typed function reference and extract its function pointer"
clauses = ["meta.reflection.result", "meta.reflection.extract", "over.over"]
mode = "run"
result = 42
years = [26]
reference_requires = {__cpp_lib_reflection = 202603}
*/
#include <meta>
using namespace std::meta;
constexpr int f(int x) noexcept {return x + 1;}
constexpr int f(long x) {return x + 2;}
using F = int(int) noexcept;
using G = int(long);
constexpr auto a = reflect_function(static_cast<F&>(f));
constexpr auto b = reflect_function(static_cast<G&>(f));
static_assert(a != b);
static_assert(extract<F*>(a)(41) == 42);
int main(){return extract<G*>(b)(40L);}
